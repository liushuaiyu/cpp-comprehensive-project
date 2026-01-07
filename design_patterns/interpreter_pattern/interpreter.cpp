// ==========================================================================
// 设计模式：解释器模式（Interpreter Pattern）
// 语言：C++20
// 环境：VS Code + MinGW
// 作者：TraeAI
// 日期：2025-12-21
//
// 【模式讲解】
// 解释器模式是一种行为型设计模式，它定义了一种语言的文法，并且建立一个解释器来解释该语言中的句子。
// 这种模式通常用于对简单语言的语法进行解析和执行。
//
// 核心角色：
// 1. 抽象表达式（Abstract Expression）：声明解释操作的接口，通常包含一个interpret()方法。
// 2. 终结符表达式（Terminal Expression）：实现与文法中的终结符相关的解释操作。
// 3. 非终结符表达式（Nonterminal Expression）：实现与文法中的非终结符相关的解释操作，
//    每个非终结符都对应文法中的一条规则。
// 4. 上下文（Context）：包含解释器之外的一些全局信息，通常用于存储解释过程中的状态。
// 5. 客户端（Client）：构建表示该文法定义的语言中一个特定句子的抽象语法树，
//    调用解释操作。
//
// 【设计原则体现】
// - 单一职责原则：每个表达式类只负责一种语法结构的解释。
// - 开闭原则：可以通过添加新的表达式类来扩展语法，而无需修改现有代码。
// - 组合复用原则：通过组合不同的表达式来构建复杂的语法结构。
//
// 【应用场景】
// - 需要解释执行一种简单语言的场景。
// - 语法相对简单且不经常变化的场景。
// - 需要将语句表示为抽象语法树的场景。
// - 如配置文件解析、正则表达式、SQL解析等。
// ==========================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stack>
#include <unordered_map>
#include <sstream>
#include <cctype>
#include <windows.h>  // 用于设置控制台编码

// 函数声明：设置控制台为UTF-8编码，解决中文乱码问题
void setupConsole();

// --------------------------------------------------------------------------
// 抽象表达式（Abstract Expression）
// --------------------------------------------------------------------------
class Expression {
public:
    virtual ~Expression() = default;
    // 解释操作：根据上下文计算表达式的值
    virtual int interpret(const std::unordered_map<std::string, int>& context) const = 0;
};

// --------------------------------------------------------------------------
// 终结符表达式（Terminal Expression）
// --------------------------------------------------------------------------

// 数字表达式
class NumberExpression : public Expression {
public:
    explicit NumberExpression(int value) : value_(value) {}
    
    int interpret(const std::unordered_map<std::string, int>& context) const override {
        return value_;
    }
    
private:
    int value_;
};

// 变量表达式
class VariableExpression : public Expression {
public:
    explicit VariableExpression(std::string variable) : variable_(std::move(variable)) {}
    
    int interpret(const std::unordered_map<std::string, int>& context) const override {
        // 查找变量在上下文中的值
        auto it = context.find(variable_);
        if (it != context.end()) {
            return it->second;
        }
        return 0;  // 变量未定义时返回0
    }
    
private:
    std::string variable_;
};

// --------------------------------------------------------------------------
// 非终结符表达式（Nonterminal Expression）
// --------------------------------------------------------------------------

// 加法表达式
class AddExpression : public Expression {
public:
    AddExpression(std::shared_ptr<Expression> left, std::shared_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}
    
    int interpret(const std::unordered_map<std::string, int>& context) const override {
        return left_->interpret(context) + right_->interpret(context);
    }
    
private:
    std::shared_ptr<Expression> left_;
    std::shared_ptr<Expression> right_;
};

// 减法表达式
class SubtractExpression : public Expression {
public:
    SubtractExpression(std::shared_ptr<Expression> left, std::shared_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}
    
    int interpret(const std::unordered_map<std::string, int>& context) const override {
        return left_->interpret(context) - right_->interpret(context);
    }
    
private:
    std::shared_ptr<Expression> left_;
    std::shared_ptr<Expression> right_;
};

// 乘法表达式
class MultiplyExpression : public Expression {
public:
    MultiplyExpression(std::shared_ptr<Expression> left, std::shared_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}
    
    int interpret(const std::unordered_map<std::string, int>& context) const override {
        return left_->interpret(context) * right_->interpret(context);
    }
    
private:
    std::shared_ptr<Expression> left_;
    std::shared_ptr<Expression> right_;
};

// 除法表达式
class DivideExpression : public Expression {
public:
    DivideExpression(std::shared_ptr<Expression> left, std::shared_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}
    
    int interpret(const std::unordered_map<std::string, int>& context) const override {
        int rightValue = right_->interpret(context);
        if (rightValue != 0) {
            return left_->interpret(context) / rightValue;
        }
        return 0;  // 避免除以零
    }
    
private:
    std::shared_ptr<Expression> left_;
    std::shared_ptr<Expression> right_;
};

// --------------------------------------------------------------------------
// 表达式解析器：构建抽象语法树
// --------------------------------------------------------------------------
class ExpressionParser {
public:
    // 解析表达式字符串，构建抽象语法树
    std::shared_ptr<Expression> parse(const std::string& expression) {
        std::vector<std::string> tokens = tokenize(expression);
        std::stack<std::shared_ptr<Expression>> operandStack;
        std::stack<std::string> operatorStack;
        
        for (const std::string& token : tokens) {
            if (isNumber(token)) {
                // 数字表达式
                int value = std::stoi(token);
                operandStack.push(std::make_shared<NumberExpression>(value));
            } else if (isVariable(token)) {
                // 变量表达式
                operandStack.push(std::make_shared<VariableExpression>(token));
            } else if (token == "(") {
                // 左括号，入栈
                operatorStack.push(token);
            } else if (token == ")") {
                // 右括号，处理括号内的表达式
                while (!operatorStack.empty() && operatorStack.top() != "(") {
                    processOperator(operandStack, operatorStack);
                }
                // 弹出左括号
                if (!operatorStack.empty()) {
                    operatorStack.pop();
                }
            } else if (isOperator(token)) {
                // 运算符，处理优先级
                while (!operatorStack.empty() && operatorStack.top() != "(" && 
                       getPrecedence(operatorStack.top()) >= getPrecedence(token)) {
                    processOperator(operandStack, operatorStack);
                }
                operatorStack.push(token);
            }
        }
        
        // 处理剩余的运算符
        while (!operatorStack.empty()) {
            processOperator(operandStack, operatorStack);
        }
        
        // 栈顶元素就是最终的表达式树
        return operandStack.top();
    }
    
private:
    // 将表达式字符串拆分为标记
    std::vector<std::string> tokenize(const std::string& expression) {
        std::vector<std::string> tokens;
        std::stringstream ss(expression);
        std::string token;
        
        char c;
        while (ss >> c) {
            if (isspace(c)) {
                continue;
            } else if (isOperator(std::string(1, c))) {
                // 运算符
                tokens.push_back(std::string(1, c));
            } else if (c == '(' || c == ')') {
                // 括号
                tokens.push_back(std::string(1, c));
            } else if (isdigit(c)) {
                // 数字
                token = c;
                while (ss.peek() != EOF && isdigit(ss.peek())) {
                    ss >> c;
                    token += c;
                }
                tokens.push_back(token);
            } else if (isalpha(c)) {
                // 变量名
                token = c;
                while (ss.peek() != EOF && (isalnum(ss.peek()) || ss.peek() == '_')) {
                    ss >> c;
                    token += c;
                }
                tokens.push_back(token);
            }
        }
        
        return tokens;
    }
    
    // 判断是否为运算符
    bool isOperator(const std::string& token) const {
        return token == "+" || token == "-" || token == "*" || token == "/";
    }
    
    // 判断是否为数字
    bool isNumber(const std::string& token) const {
        for (char c : token) {
            if (!isdigit(c)) {
                return false;
            }
        }
        return true;
    }
    
    // 判断是否为变量
    bool isVariable(const std::string& token) const {
        if (token.empty() || !isalpha(token[0])) {
            return false;
        }
        for (char c : token) {
            if (!isalnum(c) && c != '_') {
                return false;
            }
        }
        return true;
    }
    
    // 获取运算符优先级
    int getPrecedence(const std::string& op) const {
        if (op == "*" || op == "/") {
            return 2;
        } else if (op == "+" || op == "-") {
            return 1;
        }
        return 0;
    }
    
    // 处理运算符，构建表达式树
    void processOperator(std::stack<std::shared_ptr<Expression>>& operandStack, 
                         std::stack<std::string>& operatorStack) {
        if (operandStack.size() < 2 || operatorStack.empty()) {
            return;
        }
        
        std::string op = operatorStack.top();
        operatorStack.pop();
        
        std::shared_ptr<Expression> right = operandStack.top();
        operandStack.pop();
        
        std::shared_ptr<Expression> left = operandStack.top();
        operandStack.pop();
        
        std::shared_ptr<Expression> expression;
        if (op == "+" || op == "-") {
            // 避免左值引用被销毁
            if (op == "+") {
                expression = std::make_shared<AddExpression>(left, right);
            } else {
                expression = std::make_shared<SubtractExpression>(left, right);
            }
        } else if (op == "*" || op == "/") {
            if (op == "*") {
                expression = std::make_shared<MultiplyExpression>(left, right);
            } else {
                expression = std::make_shared<DivideExpression>(left, right);
            }
        }
        
        operandStack.push(expression);
    }
};

// --------------------------------------------------------------------------
// 上下文（Context）：存储变量值
// --------------------------------------------------------------------------
using Context = std::unordered_map<std::string, int>;

// --------------------------------------------------------------------------
// 客户端（Client）：主函数
// --------------------------------------------------------------------------
int main() {
    // 设置控制台为UTF-8编码，解决中文乱码问题
    setupConsole();
    
    std::cout << "=== 解释器模式演示 ===\n" << std::endl;
    
    // 创建表达式解析器
    ExpressionParser parser;
    
    // 定义变量上下文
    Context context;
    context["x"] = 10;
    context["y"] = 5;
    context["z"] = 3;
    
    // 解析并计算不同的表达式
    std::vector<std::string> expressions = {
        "x + y",
        "x - y * z",
        "(x + y) * z",
        "x / y + z",
        "x - (y + z)"
    };
    
    for (const std::string& exprStr : expressions) {
        try {
            std::shared_ptr<Expression> expr = parser.parse(exprStr);
            int result = expr->interpret(context);
            std::cout << "表达式: " << exprStr << std::endl;
            std::cout << "结果: " << result << "\n" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "表达式解析错误: " << exprStr << "\n" << e.what() << "\n" << std::endl;
        }
    }
    
    // 演示变量替换
    std::cout << "=== 变量替换演示 ===\n" << std::endl;
    context["x"] = 20;
    context["y"] = 4;
    context["z"] = 2;
    
    std::string exprStr = "(x + y) * z / (x - y)";
    std::shared_ptr<Expression> expr = parser.parse(exprStr);
    int result = expr->interpret(context);
    std::cout << "新的变量值: x=20, y=4, z=2\n";
    std::cout << "表达式: " << exprStr << std::endl;
    std::cout << "结果: " << result << std::endl;
    
    std::cout << "\n=== 演示结束 ===" << std::endl;
    
    return 0;
}

// 设置控制台为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
