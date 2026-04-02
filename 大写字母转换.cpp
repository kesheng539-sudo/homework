# C++中栈的详细操作

我将详细介绍C++中栈的各种操作，包括STL的stack容器和自定义实现。

## 一、STL stack容器详解

### 1. 头文件与声明
```cpp
#include <stack>
#include <iostream>
#include <vector>
#include <list>
#include <deque>
using namespace std;

// 基本声明方式
stack<int> s1;                    // 默认使用deque作为底层容器
stack<int, vector<int>> s2;       // 使用vector作为底层容器
stack<int, list<int>> s3;         // 使用list作为底层容器
stack<int, deque<int>> s4;        // 使用deque作为底层容器
```

### 2. 构造函数
```cpp
int main() {
    // 默认构造函数
    stack<int> s1;

    // 使用其他容器初始化
    deque<int> deq = { 1, 2, 3, 4, 5 };
    stack<int, deque<int>> s2(deq);

    // C++11起支持的移动构造函数
    stack<int> s3(move(s1));

    // 拷贝构造函数
    stack<int> s4(s2);

    return 0;
}
```

### 3. 基本操作
```cpp
void basicOperations() {
    stack<int> s;

    // 1. 入栈操作
    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);

    // 2. 访问栈顶元素
    cout << "栈顶元素: " << s.top() << endl;  // 输出: 40

    // 3. 出栈操作
    s.pop();  // 移除40
    cout << "出栈后栈顶: " << s.top() << endl;  // 输出: 30

    // 4. 检查栈是否为空
    if (s.empty()) {
        cout << "栈为空" << endl;
    }
    else {
        cout << "栈不为空" << endl;
    }

    // 5. 获取栈的大小
    cout << "栈的大小: " << s.size() << endl;  // 输出: 3

    // 6. 交换两个栈的内容
    stack<int> s2;
    s2.push(100);
    s2.push(200);

    cout << "交换前:" << endl;
    cout << "s1栈顶: " << s.top() << endl;
    cout << "s2栈顶: " << s2.top() << endl;

    s.swap(s2);  // C++11

    cout << "交换后:" << endl;
    cout << "s1栈顶: " << s.top() << endl;   // 输出: 200
    cout << "s2栈顶: " << s2.top() << endl;  // 输出: 30
}
```

### 4. 遍历栈
```cpp
void traverseStack() {
    stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    s.push(4);
    s.push(5);

    // 方法1: 通过弹出遍历（会清空栈）
    cout << "方法1 - 弹出遍历:" << endl;
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;  // 输出: 5 4 3 2 1

    // 重新填充栈
    for (int i = 1; i <= 5; i++) {
        s.push(i);
    }

    // 方法2: 使用临时栈（不改变原栈）
    cout << "方法2 - 使用临时栈:" << endl;
    stack<int> temp = s;
    while (!temp.empty()) {
        cout << temp.top() << " ";
        temp.pop();
    }
    cout << endl;  // 输出: 5 4 3 2 1

    // 方法3: 递归遍历（不改变原栈）
    cout << "方法3 - 递归遍历:" << endl;
    printStack(s);
}

// 递归打印栈
void printStack(stack<int> s) {
    if (s.empty()) {
        return;
    }
    int x = s.top();
    s.pop();
    printStack(s);
    cout << x << " ";  // 先递归再打印，实现正向输出
}
```

### 5. 复杂数据类型栈
```cpp
struct Person {
    string name;
    int age;

    Person(string n, int a) : name(n), age(a) {}

    // 重载<<运算符方便输出
    friend ostream& operator<<(ostream& os, const Person& p) {
        os << p.name << "(" << p.age << ")";
        return os;
    }
};

void complexDataStack() {
    // 存储自定义对象的栈
    stack<Person> personStack;

    // 入栈
    personStack.push(Person("Alice", 25));
    personStack.push(Person("Bob", 30));
    personStack.push(Person("Charlie", 35));

    // 访问和操作
    cout << "栈顶人物: " << personStack.top() << endl;
    personStack.pop();
    cout << "出栈后栈顶: " << personStack.top() << endl;

    // 存储指针的栈
    stack<Person*> ptrStack;
    ptrStack.push(new Person("David", 40));
    ptrStack.push(new Person("Eve", 45));

    // 注意: 需要手动释放内存
    while (!ptrStack.empty()) {
        Person* p = ptrStack.top();
        cout << *p << endl;
        delete p;
        ptrStack.pop();
    }
}
```

## 二、自定义栈的C++实现

### 1. 模板类实现（通用栈）
```cpp
#include <iostream>
#include <stdexcept>  // 用于异常处理
using namespace std;

template<typename T>
class MyStack {
private:
    T* data;           // 存储数据的数组
    int capacity;      // 栈的容量
    int topIndex;      // 栈顶索引

    // 扩容函数
    void expand() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];

        // 复制原数据
        for (int i = 0; i < capacity; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // 构造函数
    MyStack(int initialCapacity = 10) {
        capacity = initialCapacity;
        data = new T[capacity];
        topIndex = -1;
    }

    // 拷贝构造函数
    MyStack(const MyStack& other) {
        capacity = other.capacity;
        topIndex = other.topIndex;
        data = new T[capacity];

        for (int i = 0; i <= topIndex; i++) {
            data[i] = other.data[i];
        }
    }

    // 赋值运算符
    MyStack& operator=(const MyStack& other) {
        if (this != &other) {
            delete[] data;

            capacity = other.capacity;
            topIndex = other.topIndex;
            data = new T[capacity];

            for (int i = 0; i <= topIndex; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // 析构函数
    ~MyStack() {
        delete[] data;
    }

    // 入栈
    void push(const T& value) {
        if (topIndex == capacity - 1) {
            expand();
        }
        data[++topIndex] = value;
    }

    // 出栈
    void pop() {
        if (isEmpty()) {
            throw underflow_error("栈为空，不能执行pop操作");
        }
        topIndex--;
    }

    // 获取栈顶元素
    T& top() {
        if (isEmpty()) {
            throw underflow_error("栈为空，不能获取栈顶元素");
        }
        return data[topIndex];
    }

    const T& top() const {
        if (isEmpty()) {
            throw underflow_error("栈为空，不能获取栈顶元素");
        }
        return data[topIndex];
    }

    // 判断栈是否为空
    bool isEmpty() const {
        return topIndex == -1;
    }

    // 获取栈的大小
    int size() const {
        return topIndex + 1;
    }

    // 清空栈
    void clear() {
        topIndex = -1;
    }

    // 打印栈内容（调试用）
    void print() const {
        cout << "栈内容（从栈底到栈顶）: ";
        for (int i = 0; i <= topIndex; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};

// 使用示例
void testMyStack() {
    MyStack<int> stack(5);

    // 入栈
    for (int i = 1; i <= 10; i++) {
        stack.push(i);
        cout << "入栈: " << i << ", 栈大小: " << stack.size() << endl;
    }

    // 查看栈顶
    cout << "栈顶元素: " << stack.top() << endl;

    // 出栈
    while (!stack.isEmpty()) {
        cout << "出栈: " << stack.top() << endl;
        stack.pop();
    }

    // 测试异常处理
    try {
        stack.pop();
    }
    catch (const exception& e) {
        cout << "异常: " << e.what() << endl;
    }
}
```

### 2. 链表实现（动态大小）
```cpp
template<typename T>
class Node {
public:
    T data;
    Node* next;

    Node(const T& value) : data(value), next(nullptr) {}
};

template<typename T>
class LinkedStack {
private:
    Node<T>* topNode;
    int stackSize;

public:
    LinkedStack() : topNode(nullptr), stackSize(0) {}

    ~LinkedStack() {
        clear();
    }

    // 入栈
    void push(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = topNode;
        topNode = newNode;
        stackSize++;
    }

    // 出栈
    void pop() {
        if (isEmpty()) {
            throw underflow_error("栈为空，不能执行pop操作");
        }

        Node<T>* temp = topNode;
        topNode = topNode->next;
        delete temp;
        stackSize--;
    }

    // 获取栈顶元素
    T& top() {
        if (isEmpty()) {
            throw underflow_error("栈为空，不能获取栈顶元素");
        }
        return topNode->data;
    }

    const T& top() const {
        if (isEmpty()) {
            throw underflow_error("栈为空，不能获取栈顶元素");
        }
        return topNode->data;
    }

    // 判断栈是否为空
    bool isEmpty() const {
        return topNode == nullptr;
    }

    // 获取栈的大小
    int size() const {
        return stackSize;
    }

    // 清空栈
    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }

    // 遍历栈
    void traverse() const {
        Node<T>* current = topNode;
        cout << "栈内容（从栈顶到栈底）: ";
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }
};
```

## 三、栈的高级应用

### 1. 表达式求值
```cpp
#include <stack>
#include <string>
#include <cctype>
#include <cmath>
#include <map>

class ExpressionEvaluator {
private:
    // 运算符优先级
    map<char, int> precedence = {
        {'+', 1}, {'-', 1},
        {'*', 2}, {'/', 2},
        {'^', 3}
    };

    // 判断是否为运算符
    bool isOperator(char c) {
        return precedence.find(c) != precedence.end();
    }

    // 应用运算符
    double applyOperation(double a, double b, char op) {
        switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) throw runtime_error("除零错误");
            return a / b;
        case '^': return pow(a, b);
        default: throw runtime_error("未知运算符");
        }
    }

public:
    // 中缀表达式求值
    double evaluateInfix(const string& expression) {
        stack<double> values;
        stack<char> ops;

        for (int i = 0; i < expression.length(); i++) {
            char c = expression[i];

            // 跳过空格
            if (c == ' ') continue;

            // 如果是数字
            if (isdigit(c) || c == '.') {
                string numStr;
                while (i < expression.length() &&
                    (isdigit(expression[i]) || expression[i] == '.')) {
                    numStr += expression[i++];
                }
                i--;  // 回退一个字符
                values.push(stod(numStr));
            }
            // 如果是左括号
            else if (c == '(') {
                ops.push(c);
            }
            // 如果是右括号
            else if (c == ')') {
                while (!ops.empty() && ops.top() != '(') {
                    double b = values.top(); values.pop();
                    double a = values.top(); values.pop();
                    char op = ops.top(); ops.pop();
                    values.push(applyOperation(a, b, op));
                }
                ops.pop();  // 弹出左括号
            }
            // 如果是运算符
            else if (isOperator(c)) {
                while (!ops.empty() && precedence[ops.top()] >= precedence[c]) {
                    double b = values.top(); values.pop();
                    double a = values.top(); values.pop();
                    char op = ops.top(); ops.pop();
                    values.push(applyOperation(a, b, op));
                }
                ops.push(c);
            }
        }

        // 处理剩余的运算符
        while (!ops.empty()) {
            double b = values.top(); values.pop();
            double a = values.top(); values.pop();
            char op = ops.top(); ops.pop();
            values.push(applyOperation(a, b, op));
        }

        return values.top();
    }
};
```

### 2. 单调栈
```cpp
#include <vector>
#include <stack>

// 下一个更大元素
vector<int> nextGreaterElement(const vector<int>&nums) {
    int n = nums.size();
    vector<int> result(n, -1);
    stack<int> s;  // 存储索引

    for (int i = 0; i < n; i++) {
        while (!s.empty() && nums[s.top()] < nums[i]) {
            result[s.top()] = nums[i];
            s.pop();
        }
        s.push(i);
    }

    return result;
}

// 每日温度（下一个更高温度的天数）
vector<int> dailyTemperatures(const vector<int>& temperatures) {
    int n = temperatures.size();
    vector<int> result(n, 0);
    stack<int> s;  // 存储索引

    for (int i = 0; i < n; i++) {
        while (!s.empty() && temperatures[s.top()] < temperatures[i]) {
            int idx = s.top();
            s.pop();
            result[idx] = i - idx;
        }
        s.push(i);
    }

    return result;
}
```

### 3. 最小栈实现
```cpp
template<typename T>
class MinStack {
private:
    stack<T> mainStack;
    stack<T> minStack;  // 辅助栈，存储当前最小值

public:
    // 入栈
    void push(const T& value) {
        mainStack.push(value);

        if (minStack.empty() || value <= minStack.top()) {
            minStack.push(value);
        }
        else {
            minStack.push(minStack.top());
        }
    }

    // 出栈
    void pop() {
        if (mainStack.empty()) {
            throw underflow_error("栈为空");
        }
        mainStack.pop();
        minStack.pop();
    }

    // 获取栈顶元素
    T top() const {
        if (mainStack.empty()) {
            throw underflow_error("栈为空");
        }
        return mainStack.top();
    }

    // 获取最小元素
    T getMin() const {
        if (minStack.empty()) {
            throw underflow_error("栈为空");
        }
        return minStack.top();
    }

    // 判断栈是否为空
    bool empty() const {
        return mainStack.empty();
    }

    // 获取栈的大小
    size_t size() const {
        return mainStack.size();
    }
};
```

## 四、性能对比和使用建议

### 1. 不同底层容器的性能对比
```cpp
void performanceTest() {
    const int N = 1000000;

    // 测试vector作为底层容器
    auto start = chrono::high_resolution_clock::now();
    stack<int, vector<int>> s1;
    for (int i = 0; i < N; i++) s1.push(i);
    for (int i = 0; i < N; i++) s1.pop();
    auto end = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::milliseconds>(end - start);

    // 测试deque作为底层容器
    start = chrono::high_resolution_clock::now();
    stack<int> s2;  // 默认使用deque
    for (int i = 0; i < N; i++) s2.push(i);
    for (int i = 0; i < N; i++) s2.pop();
    end = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::milliseconds>(end - start);

    // 测试list作为底层容器
    start = chrono::high_resolution_clock::now();
    stack<int, list<int>> s3;
    for (int i = 0; i < N; i++) s3.push(i);
    for (int i = 0; i < N; i++) s3.pop();
    end = chrono::high_resolution_clock::now();
    auto duration3 = chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "vector: " << duration1.count() << "ms" << endl;
    cout << "deque: " << duration2.count() << "ms" << endl;
    cout << "list: " << duration3.count() << "ms" << endl;
}
```

### 2. 使用建议
1. * *默认使用deque * *：STL的stack默认使用deque，在大多数情况下性能良好
2. * *需要连续内存时使用vector * *：如果需要保证元素在内存中连续存储
3. * *避免频繁扩容时使用list * *：当push / pop操作非常频繁时
4. * *自定义实现 * *：需要特殊功能或优化特定场景时

### 3. 常见错误和注意事项
```cpp
void commonMistakes() {
    stack<int> s;

    // 错误1: 在empty()状态下调用top()或pop()
    try {
        cout << s.top();  // 运行时错误
    }
    catch (...) {
        cout << "正确捕获了错误" << endl;
    }

    // 错误2: 遍历栈时忘记恢复
    s.push(1); s.push(2); s.push(3);
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();  // 遍历后栈被清空
    }
    cout << endl;

    // 正确做法: 使用临时栈或复制栈
    s.push(1); s.push(2); s.push(3);
    stack<int> temp = s;
    while (!temp.empty()) {
        cout << temp.top() << " ";
        temp.pop();
    }
    cout << endl;

    // 错误3: 线程安全问题
    // 在多线程环境下，需要额外的同步机制
}
```

这些是C++中栈的详细操作。STL的stack提供了简单易用的接口，而自定义实现可以根据特定需求进行优化。在实际编程中，根据具体场景选择合适的实现方式非常重要。