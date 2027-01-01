// 任务一：综合复杂类 Volunteer（社区志愿者）
// 涵盖：各类数据成员、三构一析、普通/常/静态/内联/友元/运算符函数及纯虚接口
#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

// 只在第一段演示中打开生命周期轨迹，避免析构输出干扰后续运算符演示
bool gShowLife = false;

// 成员对象类型：把加入志愿组织的日期单独封装
struct JoinDate
{
    int year;
    int month;
    int day;
};

// 抽象基类：只提供纯虚接口，不能实例化
class MemberBase
{
public:
    virtual void serve() const = 0;
    virtual ~MemberBase() {}
};

class Volunteer : public MemberBase
{
private:
    static int activeCount;          // 静态成员变量：所有对象共享的在册人数
    const double HOURLY_POINTS;      // 常成员变量：每小时折算积分，只能在初始化列表赋值
    int id;                          // 基本类型变量
    char* name;                      // 基本类型变量：堆上动态字符串，需深拷贝
    double hours;                    // 基本类型变量：累计服务工时
    JoinDate joinDate;               // 类的对象成员：加入日期

    void copyName(const char* text)
    {
        size_t length = strlen(text);
        name = new char[length + 1];
        memcpy(name, text, length + 1);
    }

public:
    Volunteer();
    Volunteer(int newId, const char* newName = "匿名志愿者", double newHours = 0.0,
              JoinDate newJoinDate = JoinDate{2026, 9, 1});
    Volunteer(const Volunteer& other);
    ~Volunteer() override;
    Volunteer& operator=(const Volunteer& other);

    // 普通成员函数：修改姓名，先申请新空间再释放旧空间，避免自赋值指针失效
    void setName(const char* newName)
    {
        if (newName == nullptr) return;
        size_t length = strlen(newName);
        char* fresh = new char[length + 1];
        memcpy(fresh, newName, length + 1);
        delete[] name;
        name = fresh;
    }

    // 普通成员函数：读取数据；加const后常对象也能调用
    const char* getName() const { return name; }
    int getId() const { return id; }
    double getHours() const { return hours; }
    JoinDate getJoinDate() const { return joinDate; }

    // 常成员函数：只读打印，不修改本对象的普通数据成员
    void print() const;

    // 内联成员函数：类内定义，适合体积小、频繁调用的计算
    inline double earnedPoints() const
    {
        return hours * HOURLY_POINTS;
    }

    // 静态成员函数：没有this指针，只能直接访问静态成员
    static int getActiveCount() { return activeCount; }

    // 实现抽象基类的纯虚函数
    void serve() const override
    {
        cout << "serve(): 编号" << id << "（" << name
             << "）正在参加社区志愿服务。" << endl;
    }

    friend bool isSameBirthday(const Volunteer& first, const Volunteer& second);
    friend Volunteer operator+(const Volunteer& lhs, const Volunteer& rhs);
    friend ostream& operator<<(ostream& out, const Volunteer& v);
    friend istream& operator>>(istream& in, Volunteer& v);

    Volunteer& operator++();          // 前置++：先加1，返回自身引用
    Volunteer operator++(int);        // 后置++：先保存旧值，再加1
};

int Volunteer::activeCount = 0;

// 无参构造函数：委托有参构造函数完成初始化
Volunteer::Volunteer()
    : Volunteer(2026000, "匿名志愿者", 0.0, JoinDate{2026, 9, 1})
{
}

// 有参构造函数：后三个形参带默认值；常成员只有初始化列表这一条初始化途径
Volunteer::Volunteer(int newId, const char* newName,
                     double newHours, JoinDate newJoinDate)
    : HOURLY_POINTS(10.0), id(newId), name(nullptr),
      hours(newHours), joinDate(newJoinDate)
{
    copyName(newName == nullptr ? "匿名志愿者" : newName);
    ++activeCount;
}

// 拷贝构造函数：申请独立字符数组，属于深拷贝
Volunteer::Volunteer(const Volunteer& other)
    : HOURLY_POINTS(other.HOURLY_POINTS), id(other.id), name(nullptr),
      hours(other.hours), joinDate(other.joinDate)
{
    copyName(other.name);
    ++activeCount;
}

// 析构函数：归还动态内存并更新静态计数
Volunteer::~Volunteer()
{
    if (gShowLife)
        cout << "[析构] Volunteer(" << id << ", " << name
             << ")，在册人数变为" << (activeCount - 1) << endl;
    delete[] name;
    name = nullptr;
    --activeCount;
}

// 拷贝赋值运算符：处理自赋值，重新申请内存；常成员HOURLY_POINTS保持原值
Volunteer& Volunteer::operator=(const Volunteer& other)
{
    if (this == &other) return *this;
    char* fresh = new char[strlen(other.name) + 1];
    memcpy(fresh, other.name, strlen(other.name) + 1);
    delete[] name;
    name = fresh;
    id = other.id;
    hours = other.hours;
    joinDate = other.joinDate;
    return *this;
}

void Volunteer::print() const
{
    cout << *this << endl;
}

// 友元普通函数：不是成员函数，但可直接读取对象的私有成员joinDate
bool isSameBirthday(const Volunteer& first, const Volunteer& second)
{
    return first.joinDate.year == second.joinDate.year
        && first.joinDate.month == second.joinDate.month
        && first.joinDate.day == second.joinDate.day;
}

// 友元运算符+：合并同一志愿者的两条工时记录，返回新对象且不修改原对象
Volunteer operator+(const Volunteer& lhs, const Volunteer& rhs)
{
    return Volunteer(lhs.id, lhs.name, lhs.hours + rhs.hours, lhs.joinDate);
}

Volunteer& Volunteer::operator++()
{
    hours += 1.0;
    return *this;
}

Volunteer Volunteer::operator++(int)
{
    Volunteer old = *this;
    hours += 1.0;
    return old;
}

// 流插入运算符：按固定两位小数输出对象摘要，并恢复流原有格式
ostream& operator<<(ostream& out, const Volunteer& v)
{
    ios::fmtflags oldFlags = out.flags();
    streamsize oldPrecision = out.precision();
    out << fixed << setprecision(2)
        << "Volunteer{id=" << v.id << ", name=" << v.name
        << ", hours=" << v.hours << "h"
        << ", join=" << v.joinDate.year << "-" << setw(2) << setfill('0')
        << v.joinDate.month << "-" << setw(2) << v.joinDate.day
        << setfill(' ') << "}";
    out.flags(oldFlags);
    out.precision(oldPrecision);
    return out;
}

// 流提取运算符：先读到临时缓冲区，读取成功后再一次性写入对象
istream& operator>>(istream& in, Volunteer& v)
{
    char buffer[64];
    int newId;
    double newHours;
    JoinDate newDate;
    in >> newId;
    in.width(sizeof(buffer));
    in >> buffer >> newHours >> newDate.year >> newDate.month >> newDate.day;
    if (in)
    {
        v.id = newId;
        v.setName(buffer);
        v.hours = newHours;
        v.joinDate = newDate;
    }
    return in;
}

int main()
{
    cout << fixed << setprecision(2);
    gShowLife = true;
    cout << "=== 1. 三构一析与静态计数 ===" << endl;
    {
        cout << "-- 进入作用域，创建3个对象 --" << endl;
        Volunteer a;
        Volunteer b(2026999);
        Volunteer c(2026001, "张浩群", 12.5, JoinDate{2026, 9, 1});
        b.print();
        c.print();
        cout << "scope active = " << Volunteer::getActiveCount() << endl;
        cout << "-- 离开作用域，自动析构 --" << endl;
    }
    gShowLife = false;
    cout << "after scope active = " << Volunteer::getActiveCount() << endl;

    cout << "\n=== 2. 深拷贝构造与深拷贝赋值 ===" << endl;
    Volunteer origin(2026002, "李明", 6.0, JoinDate{2026, 10, 8});
    Volunteer copied(origin);
    cout << "origin = " << origin << endl;
    cout << "copied = " << copied << endl;
    cout << "name ptr: origin=" << static_cast<const void*>(origin.getName())
         << ", copied=" << static_cast<const void*>(copied.getName()) << endl;
    copied.setName("李明（副本）");
    ++copied;
    cout << "after modify copied: origin = " << origin << endl;
    cout << "after modify copied: copied = " << copied << endl;
    Volunteer assigned;
    assigned = origin;
    assigned.setName("李明（赋值副本）");
    cout << "assigned = origin; then renamed: " << assigned << endl;
    cout << "origin stays = " << origin << endl;

    cout << "\n=== 3. 普通、常、静态与内联成员函数 ===" << endl;
    Volunteer member(2026003, "王芳", 8.0, JoinDate{2026, 11, 2});
    cout << "getName() = " << member.getName() << endl;
    member.setName("王芳（宣传组）");
    cout << "after setName() = " << member << endl;
    const Volunteer readOnly(2026004, "赵强", 4.0, JoinDate{2026, 12, 5});
    cout << "const object -> print(): ";
    readOnly.print();
    cout << "inline earnedPoints() = " << readOnly.earnedPoints() << endl;
    cout << "static getActiveCount() = " << Volunteer::getActiveCount() << endl;

    cout << "\n=== 4. 友元函数与运算符重载 ===" << endl;
    Volunteer first(2026005, "陈晨", 10.0, JoinDate{2026, 9, 1});
    Volunteer extra(2026005, "陈晨", 2.5, JoinDate{2026, 9, 1});
    Volunteer total = first + extra;
    cout << "first + extra = " << total << endl;
    ++first;
    cout << "++first -> " << first << endl;
    Volunteer old = first++;
    cout << "first++ old = " << old << endl;
    cout << "first now = " << first << endl;
    Volunteer otherBirthday(2026006, "周宁", 3.0, JoinDate{2026, 9, 2});
    cout << boolalpha;
    cout << "isSameBirthday(first, extra) = " << isSameBirthday(first, extra) << endl;
    cout << "isSameBirthday(first, otherBirthday) = "
         << isSameBirthday(first, otherBirthday) << endl;

    cout << "\n=== 5. 流运算符与纯虚接口 ===" << endl;
    Volunteer input;
    cout << "input(id name hours year month day): ";
    cin >> input;
    cout << "after operator>>: " << input << endl;
    MemberBase& role = input;
    role.serve();
    const MemberBase& constRole = readOnly;
    constRole.serve();
    return 0;
}
