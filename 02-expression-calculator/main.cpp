//2019323043 신동현
#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cmath>
#include <map>
#include <stdexcept>
using namespace std;

// 문자열이 유효한 연산자인지 확인하는 함수
bool is_operator(char c) {
    // +, -, *, /, %, ^ 연산자를 검사, 해당 연산자라면 true 아니라면 false 반환
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

// 괄호 불균형 확인
void check_parentheses(const string& expression)
{
    // 검사를 위한 임시 스택 생성
    stack<char> imsi;
    // 입력된 문자열을 한 글자씩 순회
    for (char c : expression)
    {
        // 여는 괄호 ( [, { 을 만나면 스택에 넣음
        if (c == '(' || c == '[' || c == '{')
        {
            imsi.push(c);
        }
        // 닫는 괄호 ) ], } 을 만나면 스택에서 꺼냄
        else if (c == ')' || c == ']' || c == '}')
        {
            if (imsi.empty())
            {
                throw runtime_error("Error! (unbalanced parentheses)"); // 닫는 괄호가 많음
            }
            char open = imsi.top();
            imsi.pop();
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{'))
            {
                throw runtime_error("Error! (unbalanced parentheses)"); // 짝이 맞지 않음
            }
        }
    }
    if (!imsi.empty())
    {
        throw runtime_error("Error! (unbalanced parentheses)"); // 여는 괄호가 남음
    }
}


// 공백 구분 전처리
string preprocess_expression(const string& expression)
{
    // 결과 저장할 문자열
    string result;
    // 식을 한글자씩 순회
    for (size_t i = 0; i < expression.length(); ++i)
    {
        char c = expression[i];
        // 연산자 또는 괄호를 만나면 공백으로 구분
        if (is_operator(c) || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}')
        {
            // 음수 처리: 맨 처음이거나 앞에 연산자가 아니면 - 를 붙임
            if (c == '-' && (i == 0 || !isdigit(expression[i - 1]) && expression[i - 1] != ')'))
            {
                result += c;
            }
            else
            {
                // 앞뒤에 공백을 추가하여 연산자를 분리
                result += " ";
                result += c;
                result += " ";
            }
        }
        else
        {
            // 숫자는 그대로 삽입
            result += c;
        }
    }
    return result;
}

// Function to determine precedence of operators
int precedence(char op) {
    // ^ 연산자는 우선순위가 가장 높음 (3)
    if (op == '^') return 3;
    // *, /, % 연산자는 우선순위가 2
    if (op == '*' || op == '/' || op == '%') return 2;
    // +, - 연산자는 우선순위가 1
    if (op == '+' || op == '-') return 1;
    // 다른 문자는 우선순위가 0
    return 0;
}

// Function to apply an operator to two operands
int apply_operator(int a, int b, char op) {
    // operator에 따라 해당하는 연산 수행하도록 스위치문
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': if (b == 0) throw runtime_error("Error! (division by zero)"); return a / b;  // 0으로 나누기 에러 처리
    case '%': if (b == 0) throw runtime_error("Error! (modulo by zero)"); return a % b;  // 0으로 나머지 에러 처리
    case '^': return pow(a, b);
    default: throw runtime_error("Unknown operator"); //이외 op는 에러로 처리
    }
}


// Function to evaluate postfix expression
int evaluate_postfix(const string& postfix) {
    // 피연산자 저장을 위한 스택 생성
    stack<int> operands;
    // 입력된 postfix 문자열을 token 단위로 읽기 쉽게 하기 위해 istringstream 객체에 저장
    istringstream iss(postfix);
    // 각 토큰을 저장할 임시 문자열 변수
    string token;

    // postfix를 토큰 단위로 읽어 처리
    while (iss >> token) {
        // 숫자를 만나면 스택에 push
        if (isdigit(token[0]) || (token[0] == '-' && token.size() > 1)) //음수 처리
        {
            operands.push(stoi(token));
        }
        // 연산자를 만나면 스택에서 두 개의 피연산자를 pop하여 계산 후 다시 push
        else if (is_operator(token[0])) {
            if (operands.size() < 2) throw runtime_error("Invalid expression");
            int b = operands.top(); operands.pop();
            int a = operands.top(); operands.pop();
            operands.push(apply_operator(a, b, token[0]));
        }
    }
    // 스택에 하나의 값만 남아 있어야 올바른 표현식
    if (operands.size() != 1) throw runtime_error("Invalid expression");
    return operands.top();
}

// Function to check if a line is the end of input
bool is_end_of_input(const string& line) {
    //입력된 문자열이 EOI인지 확인, 맞다면 true, 아니면 false 반환
    return line == "EOI";
}

// Function to convert infix to postfix using the Shunting Yard algorithm
string infix_to_postfix(const string& infix) {
    // 연산자 스택
    stack<char> operators;
    // postfix 문자열
    string postfix;
    // 입력 문자열을 스트림으로 변환
    istringstream iss(infix);
    // 토큰 (숫자, 연산자, 괄호)
    string token;

    // 숫자 토큰 처리
    while (iss >> token) {
        if (isdigit(token[0]) || (token[0] == '-' && token.size() > 1)) {
            // 숫자 토큰은 공백과 함께 postfix에 추가
            postfix += token + " ";
        }
        // 연산자 토큰 처리
        else if (is_operator(token[0])) {
            // 스택이 비어있지 않고 현재 연산자보다 스택 탑 연산자 우선순위가 같거나 높으면
            while (!operators.empty() && precedence(operators.top()) >= precedence(token[0])) {
                if (token[0] == '^' && operators.top() == '^') break;
                // 스택 탑 연산자를 postfix에 추가
                postfix += operators.top();
                // 공백 추가
                postfix += " ";
                // 스택에서 꺼냄
                operators.pop();
            }
            // 현재 연산자를 스택에 push
            operators.push(token[0]);
        }
        // 여는 괄호 토큰 처리
        else if (token[0] == '(' || token[0] == '[' || token[0] == '{') {
            // 여는 괄호를 스택에 push
            operators.push(token[0]);
        }
        // 닫는 괄호 토큰 처리
        else if (token[0] == ')' || token[0] == ']' || token[0] == '}') {
            char open_symbol = (token[0] == ')') ? '(' : (token[0] == ']') ? '[' : '{';
            // 스택이 비어있지 않고 스택 탑 연산자가 해당 닫는 괄호와 일치하지 않으면
            while (!operators.empty() && operators.top() != open_symbol) {
                // 스택 탑 연산자를 postfix에 추가
                postfix += operators.top();
                // 공백 추가
                postfix += " ";
                // 스택에서 꺼냄
                operators.pop();
            }
            // 스택이 비어 있거나 스택 탑 연산자가 해당 여는 괄호와 일치하지 않으면 에러
            if (operators.empty() || operators.top() != open_symbol) {
                throw runtime_error("Error! (unbalanced grouping symbols)");
            }
            // 해당 여는 괄호를 스택에서 꺼냄
            operators.pop();
        }
        else {
            // 유효하지 않은 문자열 처리
            throw runtime_error("Error! (invalid character in expression)");
        }
    }

    // 스택에 남은 연산자 처리
    while (!operators.empty()) {
        // 여는 괄호가 남아 있으면 에러
        if (operators.top() == '(' || operators.top() == '[' || operators.top() == '{') {
            throw runtime_error("Error! (unbalanced grouping symbols)");
        }
        // 스택 탑 연산자를 postfix에 추가
        postfix += operators.top();
        // 공백 추가
        postfix += " ";
        // 스택에서 꺼냄
        operators.pop();
    }

    // postfix 반환
    return postfix;
}

// Function to evaluate an expression line by line
void evaluate_expression(const string& expression) {
    try {
        // 입력된 식의 괄호가 균형을 이루는지 확인
        check_parentheses(expression);

        // 연산자와 숫자 사이에 공백을 추가
        string preprocessed = preprocess_expression(expression);

        // Shunting Yard 알고리즘을 사용하여 infix를 postfix로 변환
        string postfix = infix_to_postfix(preprocessed);

        // 스택을 사용하여 postfix 계산
        int result = evaluate_postfix(postfix);

        // 계산된 결과 출력
        cout << result << endl;

    }
    catch (const runtime_error& e) {
        // 에러 처리
        cout << e.what() << endl;
    }
}

int main() {
    string line;
    // 사용자로부터 한 줄씩 입력 받기
    while (getline(cin, line)) {
        // is_end_of_input함수를 통해 EOI가 입력되었다면 break, 시스템을 종료
        if (is_end_of_input(line)) break;
        // evaluate_expression 함수를 호출하여 입력된 표현식을 처리
        evaluate_expression(line);
    }
    return 0;
}
