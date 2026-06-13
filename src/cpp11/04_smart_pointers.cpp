/*
理论摘要：
- 智能指针以 RAII 方式把资源释放绑定到对象生命周期。
- unique_ptr 表示唯一所有权；shared_ptr 表示共享寿命；weak_ptr 表示非拥有观察。
- 默认使用值对象或 unique_ptr，只有真实共享寿命时才使用 shared_ptr。
- shared_ptr 的核心是控制块：它保存强/弱引用计数和删除器等状态。
- weak_ptr 适合缓存、观察者和打破循环引用；使用对象前必须先 lock。
- enable_shared_from_this 用于从已被 shared_ptr 管理的对象安全取得共享所有权。
- 裸指针可以表达非拥有观察，但不能从同一裸指针构造多个独立 shared_ptr。
详细理论：docs/theory/cpp11.md - 4. 智能指针与所有权
*/
#include <cstdio>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Resource {
public:
    explicit Resource(int id) : id_(id) {
        cout << "Resource " << id_ << " constructed\n";
    }

    ~Resource() {
        cout << "Resource " << id_ << " destroyed\n";
    }

    void use() const {
        cout << "Using resource " << id_ << '\n';
    }

private:
    int id_;
};

unique_ptr<Resource> makeResource(int id) {
    // C++11 没有 std::make_unique，受控工厂是裸 new 的合理边界。
    return unique_ptr<Resource>{new Resource{id}};
}

void consumeResource(unique_ptr<Resource> resource) {
    cout << "consumeResource owns the resource\n";
    resource->use();
}

void observeResource(const Resource* resource) {
    // 裸指针在这里明确表示非拥有观察，不负责释放。
    if (resource != nullptr) {
        cout << "observeResource does not own the resource\n";
        resource->use();
    }
}

void uniqueOwnershipDemo() {
    cout << "\n--- 1. unique_ptr: ownership transfer and function boundaries ---\n";
    auto resource = makeResource(1);
    observeResource(resource.get());

    auto moved = std::move(resource);
    cout << "source after move is null: " << boolalpha << (resource == nullptr) << '\n';
    consumeResource(std::move(moved));
    cout << "caller after consume is null: " << (moved == nullptr) << '\n';
}

struct FileCloser {
    const char* path;

    void operator()(FILE* file) const noexcept {
        if (file != nullptr) {
            fclose(file);
            remove(path);
            cout << "unique_ptr custom deleter released FILE\n";
        }
    }
};

FILE* openDemoFile(const char* path) {
#ifdef _MSC_VER
    FILE* file = nullptr;
    return fopen_s(&file, path, "w+b") == 0 ? file : nullptr;
#else
    return fopen(path, "w+b");
#endif
}

void customDeleterAndArrayDemo() {
    cout << "\n--- 2. unique_ptr: arrays and custom deleters ---\n";

    unique_ptr<int[]> values{new int[4]};
    for (int i = 0; i < 4; ++i) {
        values[i] = i * i;
    }
    cout << "unique_ptr array values:";
    for (int i = 0; i < 4; ++i) {
        cout << ' ' << values[i];
    }
    cout << '\n';

    const char* path = "smart_pointer_demo.tmp";
    unique_ptr<FILE, FileCloser> file{openDemoFile(path), FileCloser{path}};
    if (file != nullptr) {
        fputs("RAII manages C resources too\n", file.get());
    } else {
        cout << "tmpfile could not be created\n";
    }
}

class Shape {
public:
    virtual ~Shape() = default;
    virtual const char* name() const noexcept = 0;
};

class Circle final : public Shape {
public:
    const char* name() const noexcept override {
        return "circle";
    }
};

class Rectangle final : public Shape {
public:
    const char* name() const noexcept override {
        return "rectangle";
    }
};

void polymorphicCollectionDemo() {
    cout << "\n--- 3. unique_ptr: polymorphic collection ---\n";

    vector<unique_ptr<Shape>> shapes;
    shapes.emplace_back(new Circle{});
    shapes.emplace_back(new Rectangle{});

    for (const auto& shape : shapes) {
        cout << "Polymorphic draw: " << shape->name() << '\n';
    }
}

struct Document {
    explicit Document(string text) : title{"Smart Pointers"}, content{std::move(text)} {}

    string title;
    string content;
};

void sharedOwnershipAndAliasingDemo() {
    cout << "\n--- 4. shared_ptr: control block and aliasing constructor ---\n";

    auto document = make_shared<Document>("Shared ownership keeps the document alive");
    shared_ptr<string> content_view{document, &document->content};

    cout << "owner count after aliasing: " << document.use_count() << '\n';
    cout << "Aliasing pointer shares owner: " << boolalpha
         << (!content_view.owner_before(document) && !document.owner_before(content_view)) << '\n';

    document.reset();
    cout << "content after original owner reset: " << *content_view << '\n';

    cout << "make_shared usually allocates object and control block together\n";
    cout << "shared_ptr(new T) usually uses separate object and control-block allocations\n";
}

class ResourceCache {
public:
    shared_ptr<Resource> get(const string& key, int id) {
        const auto found = entries_.find(key);
        if (found != entries_.end()) {
            if (auto existing = found->second.lock()) {
                cout << "Cache hit\n";
                return existing;
            }
        }

        auto created = make_shared<Resource>(id);
        entries_[key] = created;
        cout << "Cache miss: created resource\n";
        return created;
    }

private:
    map<string, weak_ptr<Resource>> entries_;
};

void weakCacheDemo() {
    cout << "\n--- 5. weak_ptr: non-owning cache ---\n";

    ResourceCache cache;
    auto first = cache.get("image", 20);
    auto second = cache.get("image", 21);
    cout << "cache returned same live object: " << (first == second) << '\n';

    first.reset();
    second.reset();
    auto recreated = cache.get("image", 22);
    recreated->use();
    cout << "Cache entry expired and was recreated\n";
}

class Child;

class Parent {
public:
    ~Parent() {
        cout << "Parent destroyed\n";
    }

    shared_ptr<Child> child;
};

class Child {
public:
    ~Child() {
        cout << "Child destroyed\n";
    }

    weak_ptr<Parent> parent;

    void visitParent() const {
        if (auto owner = parent.lock()) {
            cout << "Child safely accessed live parent\n";
        } else {
            cout << "Parent no longer exists\n";
        }
    }
};

void cycleBreakingDemo() {
    cout << "\n--- 6. weak_ptr: breaking ownership cycles ---\n";

    {
        auto parent = make_shared<Parent>();
        auto child = make_shared<Child>();
        parent->child = child;
        child->parent = parent;
        child->visitParent();
    }

    cout << "Parent and Child destroyed without cycle\n";
}

class Session : public enable_shared_from_this<Session> {
public:
    static shared_ptr<Session> create() {
        return shared_ptr<Session>{new Session{}};
    }

    shared_ptr<Session> sharedHandle() {
        return shared_from_this();
    }

private:
    Session() = default;
};

void sharedFromThisDemo() {
    cout << "\n--- 7. enable_shared_from_this ---\n";

    auto session = Session::create();
    auto handle = session->sharedHandle();
    cout << "shared_from_this owner count: " << session.use_count() << '\n';
    cout << "shared_from_this shares control block: " << boolalpha
         << (!session.owner_before(handle) && !handle.owner_before(session)) << '\n';

    cout << "shared_from_this is valid only after shared_ptr ownership is established\n";
}

void dangerousPatternsDemo() {
    cout << "\n--- 8. Dangerous patterns (explained, not executed) ---\n";
    cout << "Never create two shared_ptr objects from one raw pointer\n";
    cout << "Each would create a separate control block and delete the object twice\n";
    cout << "Do not call shared_from_this on an object not owned by shared_ptr\n";
    cout << "Do not use use_count() for synchronization or business decisions\n";
}

int main() {
    cout << "=== C++11: Smart Pointers in Real Ownership Scenarios ===\n";

    uniqueOwnershipDemo();
    customDeleterAndArrayDemo();
    polymorphicCollectionDemo();
    sharedOwnershipAndAliasingDemo();
    weakCacheDemo();
    cycleBreakingDemo();
    sharedFromThisDemo();
    dangerousPatternsDemo();

    cout << "\n=== All smart pointer scenarios completed ===\n";
    return 0;
}

/*
==================== 练习题 ====================
任务 A：实现返回 unique_ptr<Resource> 的工厂，并设计“观察但不拥有”和“消费所有权”两个函数接口。
任务 B：用 unique_ptr<FILE, Deleter> 管理 C 文件资源，并解释删除器为何属于指针类型的一部分。
任务 C：建立 vector<unique_ptr<Base>> 多态集合，验证基类必须具有虚析构函数。
任务 D：使用 shared_ptr 的别名构造函数让成员视图共享整个对象的生命周期。
任务 E：使用 map<Key, weak_ptr<Value>> 实现不会阻止对象释放的缓存。
任务 F：设计 Parent/Child 双向关系，使用 weak_ptr 打破循环引用。
任务 G：使用 enable_shared_from_this 安全返回当前对象的 shared_ptr。
分析题：为什么不能用同一裸指针分别构造两个 shared_ptr？make_shared 有什么分配优势？
验收条件：所有场景正常析构；缓存对象可过期重建；没有重复释放或悬空访问。
参考答案：docs/solutions/cpp11.md - 4. 智能指针
*/
