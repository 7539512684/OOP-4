// 任务二：三种继承方式的访问控制、构造析构、同名覆盖与赋值兼容性验证
#include <iostream>
#include <type_traits>
using namespace std;

// 仅用于观察构造/析构次序的开关；关闭时输出更简洁
bool gTrace = false;

class Base
{
public:
    int a;
protected:
    int b;
private:
    static int count;
    int c;
public:
    Base(int av = 1, int bv = 2, int cv = 3) : a(av), b(bv), c(cv)
    {
        ++count;
        if (gTrace)
            cout << "  Base(" << a << "," << b << "," << c
                 << ")构造，count=" << count << endl;
    }
    Base(const Base& other) : a(other.a), b(other.b), c(other.c)
    {
        ++count;
        if (gTrace) cout << "  Base拷贝构造，count=" << count << endl;
    }
    Base& operator=(const Base& other)
    {
        if (this != &other)
        {
            a = other.a;
            b = other.b;
            c = other.c;
        }
        return *this;
    }
    ~Base()
    {
        if (gTrace)
            cout << "  Base(" << a << "," << b << "," << c
                 << ")析构，count变为" << count - 1 << endl;
        --count;
    }
    void print()
    {
        cout << "Base::print -> a=" << a << ", b=" << b << ", c=" << c << endl;
    }
    static int Manage() { return count; }
};

int Base::count = 0;

// 1. 公有继承：Base的public/protected在Derived1中访问属性不变
class Derived1 : public Base
{
public:
    int a;                      // 与Base::a同名，有意遮蔽基类成员
    Derived1(int ba = 11, int bb = 22, int bc = 33, int da = 101)
        : Base(ba, bb, bc), a(da)
    {
        if (gTrace) cout << "  Derived1构造体：Base先构造，本类a=" << a << endl;
    }
    ~Derived1()
    {
        if (gTrace) cout << "  Derived1析构体：先执行本类析构，再析构Base" << endl;
    }
    // 与Base::print同名但参数不同，Derived1作用域内会遮蔽基类所有print
    void print(const char* tag)
    {
        cout << tag << " Derived1::print -> a(Derived1)=" << a << endl;
    }
    // 类内直接使用继承来的public a、protected b以及public print()
    void accessBaseMembers()
    {
        cout << "  Derived1内部：Base::a=" << Base::a << ", b=" << b << endl;
        cout << "  ";
        Base::print();
    }
private:
    int d1code = 1001;
};

// public继承链的孙子类：Base::a仍为public，b仍为protected
class Grand1 : public Derived1
{
public:
    Grand1(int ba = 11, int bb = 22, int bc = 33, int da = 101)
        : Derived1(ba, bb, bc, da), grandCode(1101)
    {
        if (gTrace) cout << "  Grand1构造体" << endl;
    }
    ~Grand1()
    {
        if (gTrace) cout << "  Grand1析构体" << endl;
    }
    void accessBaseMembers()
    {
        cout << "  Grand1内部：Base::a=" << Base::a << ", b=" << b
             << ", Derived1::a=" << a << endl;
        cout << "  ";
        Base::print();
    }
private:
    int grandCode;
};

// 仅用于演示“基类 -> 成员对象 -> 派生类”构造、析构先后关系的观察对象
class TraceMember
{
public:
    int value;
    TraceMember(int v = 0) : value(v)
    {
        if (gTrace) cout << "  TraceMember(" << value << ")构造" << endl;
    }
    ~TraceMember()
    {
        if (gTrace) cout << "  TraceMember(" << value << ")析构" << endl;
    }
};

// 2. 保护继承：Base的public/protected在Derived2中都变为protected
class Derived2 : protected Base
{
private:
    TraceMember member;
    int d2code;
public:
    Derived2(int av = 21, int bv = 22, int cv = 23, int code = 2002)
        : Base(av, bv, cv), member(200), d2code(code)
    {
        if (gTrace) cout << "  Derived2构造体：d2code=" << d2code << endl;
    }
    ~Derived2()
    {
        if (gTrace) cout << "  Derived2析构体" << endl;
    }
    // 类内可以访问继承来的a、b和print()；类外不能直接访问它们
    void accessBaseMembers()
    {
        cout << "  Derived2内部：a=" << a << ", b=" << b << endl;
        cout << "  ";
        print();
    }
};

// 保护继承链的孙子类：a、b、print()在Grand2中仍是protected，类内可访问
class Grand2 : public Derived2
{
private:
    int grandCode;
public:
    Grand2(int av = 31, int bv = 32, int cv = 33)
        : Derived2(av, bv, cv), grandCode(3303)
    {
        if (gTrace) cout << "  Grand2构造体" << endl;
    }
    ~Grand2()
    {
        if (gTrace) cout << "  Grand2析构体" << endl;
    }
    void accessBaseMembers()
    {
        cout << "  Grand2内部：a=" << a << ", b=" << b << endl;
        cout << "  ";
        print();
    }
};

// 3. 私有继承：Base的public/protected在Derived3中都变为private
class Derived3 : private Base
{
private:
    int d3code;
public:
    Derived3(int av = 41, int bv = 42, int cv = 43, int code = 4004)
        : Base(av, bv, cv), d3code(code)
    {
        if (gTrace) cout << "  Derived3构造体：d3code=" << d3code << endl;
    }
    ~Derived3()
    {
        if (gTrace) cout << "  Derived3析构体" << endl;
    }
    // 类内仍可使用私有继承来的a、b、print()；类外不可见
    void accessBaseMembers()
    {
        cout << "  Derived3内部：a=" << a << ", b=" << b << endl;
        cout << "  ";
        print();
    }
};

// 私有继承链的孙子类：a、b、print()在Derived3中已是private，Grand3不能直接访问
class Grand3 : public Derived3
{
private:
    int grandCode;
public:
    Grand3() : Derived3(51, 52, 53), grandCode(5505)
    {
        if (gTrace) cout << "  Grand3构造体" << endl;
    }
    ~Grand3()
    {
        if (gTrace) cout << "  Grand3析构体" << endl;
    }
    void askParent()
    {
        cout << "  Grand3不能直接访问a、b、print()，"
             << "只能调用Derived3的公有接口：" << endl;
        accessBaseMembers();
    }
};

// 编译期验证：只有public继承形成的派生类指针才能隐式转换为Base*
static_assert(is_convertible<Derived1*, Base*>::value,
              "public inheritance must convert");
static_assert(!is_convertible<Derived2*, Base*>::value,
              "protected inheritance blocks outside conversion");
static_assert(!is_convertible<Derived3*, Base*>::value,
              "private inheritance blocks outside conversion");
static_assert(is_convertible<Grand1*, Base*>::value,
              "public chain stays public");
static_assert(!is_convertible<Grand2*, Base*>::value,
              "protected chain stays protected");
static_assert(!is_convertible<Grand3*, Base*>::value,
              "private chain stays inaccessible");

int main()
{
    cout << "=== 1. 三种继承的成员访问 ===" << endl;
    {
        Derived1 d1(11, 22, 33, 101);
        cout << "[public] Derived1: 类外访问继承的public Base::a="
             << d1.Base::a << endl;
        d1.accessBaseMembers();
        Derived2 d2(21, 22, 23);
        cout << "[protected] Derived2:" << endl;
        d2.accessBaseMembers();
        Derived3 d3(41, 42, 43);
        cout << "[private] Derived3:" << endl;
        d3.accessBaseMembers();
        Grand1 g1(12, 23, 34, 102);
        cout << "[public chain] Grand1:" << endl;
        g1.accessBaseMembers();
        Grand2 g2(32, 33, 34);
        cout << "[protected chain] Grand2:" << endl;
        g2.accessBaseMembers();
        Grand3 g3;
        cout << "[private chain] Grand3:" << endl;
        g3.askParent();
        cout << "sizeof: Base=" << sizeof(Base) << ", Derived1=" << sizeof(Derived1)
             << ", Derived2=" << sizeof(Derived2) << ", Derived3=" << sizeof(Derived3)
             << ", Grand3=" << sizeof(Grand3) << endl;
        cout << "objects alive, Base::Manage()=" << Base::Manage() << endl;
    }
    cout << "after block, Base::Manage()=" << Base::Manage() << endl;

    cout << "\n=== 2. 同名覆盖与作用域限定 ===" << endl;
    {
        Derived1 d(7, 8, 9, 700);
        cout << "d.a(Derived1)=" << d.a << ", d.Base::a(Base)=" << d.Base::a << endl;
        d.print("[Derived1作用域]");
        d.Base::print();
        Base* p = &d;
        cout << "通过Base*调用非虚print(): ";
        p->print();
    }

    cout << "\n=== 3. 构造与析构次序：Grand2 ===" << endl;
    gTrace = true;
    {
        cout << "-- begin scope --" << endl;
        Grand2 obj(31, 32, 33);
        cout << "inside scope, Base::Manage()=" << Base::Manage() << endl;
        cout << "-- end scope --" << endl;
    }
    gTrace = false;
    cout << "after scope, Base::Manage()=" << Base::Manage() << endl;

    cout << "\n=== 4. 赋值兼容性：public派生可隐式转换为Base ===" << endl;
    {
        Derived1 d(11, 22, 33, 101);
        Base b(1, 1, 1);
        b = d;                          // ① 对象赋值：只复制Base子对象
        cout << "Base b; b = d;             -> ";
        b.print();
        Base* pt = &d;                  // ② 基类指针指向派生对象
        cout << "Base* pt = &d; pt->print() -> ";
        pt->print();
        Base& rf = d;                   // ③ 基类引用绑定派生对象
        cout << "Base& rf = d; rf.print()   -> ";
        rf.print();
        Base sliced = d;                // ④ 用派生对象初始化基类对象：对象切片
        cout << "Base sliced = d;           -> ";
        sliced.print();
        cout << boolalpha
             << "is_convertible<Derived1*,Base*>="
             << is_convertible<Derived1*, Base*>::value << endl
             << "is_convertible<Derived2*,Base*>="
             << is_convertible<Derived2*, Base*>::value << endl
             << "is_convertible<Derived3*,Base*>="
             << is_convertible<Derived3*, Base*>::value << endl;
        cout << "objects alive, Base::Manage()=" << Base::Manage() << endl;
    }
    return 0;
}
