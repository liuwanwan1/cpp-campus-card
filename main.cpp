#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <time>
#include <map>

using namespace std;

class Card {
private:
    string cardId;
    string holder;
    string account;
    string password;
    double balance;

public:
    Card() : balance(0.0) {}

    Card(const string& cid, const string& h, const string& acc, const string& pwd, double bal)
        : cardId(cid), holder(h), account(acc), password(pwd), balance(bal) {}

    string getCardId() const { return cardId; }
    string getHolder() const { return holder; }
    string getAccount() const { return account; }
    string getPassword() const { return password; }
    double getBalance() const { return balance; }

    void setCardId(const string& cid) { cardId = cid; }
    void setHolder(const string& h) { holder = h; }
    void setAccount(const string& acc) { account = acc; }
    void setPassword(const string& pwd) { password = pwd; }
    void setBalance(double bal) { balance = bal; }

    void recharge(double amount) { balance += amount; }

    bool consume(double amount) {
        if (amount > balance) return false;
        balance -= amount;
        return true;
    }

    bool checkLowBalance() const {
        return balance < 20.0;
    }

    bool checkPassword(const string& pwd) const {
        return password == pwd;
    }

    friend ostream& operator<<(ostream& out, const Card& c) {
        out << c.cardId << "|" << c.holder << "|" << c.account << "|"
           << c.password << "|" << c.balance;
        return out;
    }

    friend istream& operator>>(istream& in, Card& c) {
        getline(in, c.cardId, '|');
        getline(in, c.holder, '|');
        getline(in, c.account, '|');
        getline(in, c.password, '|');
        string balStr;
        getline(in, balStr);
        c.balance = stod(balStr);
        return in;
    }

    void display() const {
        cout << left << setw(12) << cardId
             << setw(12) << holder
             << setw(12) << account
             << setw(12) << "******"
             << setw(10) << fixed << setprecision(2) << balance;
        if (checkLowBalance()) {
            cout << " [余额不足]";
        }
        cout << endl;
    }

    void displayDetail() const {
        cout << "卡号: " << cardId << endl;
        cout << "持卡人: " << holder << endl;
        cout << "账户: " << account << endl;
        cout << "余额: " << balance << " 元" << endl;
        if (checkLowBalance()) {
            cout << "提醒：余额不足20元，请及时充值！" << endl;
        }
    }
};

class CardSystem {
private:
    vector<Card> cards;
    string filename;
    string logFilename;
    Card* currentCard;

    string getCurrentTime() const {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        char buf[20];
        sprintf(buf, "%04d-%02d-%02d %02d:%02d:%02d",
                1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday,
                ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
        return string(buf);
    }

    void writeLog(const string& content) {
        ofstream out(logFilename, ios::app);
        if (out) {
            out << getCurrentTime() << " " << content << endl;
            out.close();
        }
    }

    bool isValidCardId(const string& id) const {
        return !id.empty() && id.length() <= 20;
    }

    bool confirmAction(const string& message) const {
        char c;
        cout << message << " (y/n): ";
        cin >> c;
        return c == 'y' || c == 'Y';
    }

public:
    CardSystem(const string& fname = "cards.txt", const string& logname = "card_log.txt")
        : filename(fname), logFilename(logname), currentCard(nullptr) {
        loadFromFile();
    }

    ~CardSystem() {
        saveToFile();
    }

    void registerCard() {
        string cid, holder, account, password;
        cout << "请输入卡号: ";
        cin.ignore();
        getline(cin, cid);
        if (!isValidCardId(cid)) {
            cout << "卡号无效！" << endl;
            return;
        }

        auto it = find_if(cards.begin(), cards.end(),
            [&cid](const Card& c) { return c.getCardId() == cid; });
        if (it != cards.end()) {
            cout << "该卡号已存在！" << endl;
            return;
        }

        cout << "请输入持卡人姓名: ";
        getline(cin, holder);
        cout << "请输入账户: ";
        getline(cin, account);
        cout << "请输入密码: ";
        getline(cin, password);
        if (password.length() < 6) {
            cout << "密码长度至少6位！" << endl;
            return;
        }

        cards.push_back(Card(cid, holder, account, password, 0.0));
        writeLog("注册新卡: " + cid + " 持卡人: " + holder);
        cout << "注册成功！" << endl;
    }

    void addSampleData() {
        cards.push_back(Card("C001", "张三", "zs001", "123456", 100.0));
        cards.push_back(Card("C002", "李四", "ls002", "123456", 50.0));
        cards.push_back(Card("C003", "王五", "ww003", "123456", 15.0));
        cout << "已添加3条示例数据！" << endl;
    }

    bool login() {
        string account, password;
        cout << "请输入账户: ";
        cin.ignore();
        getline(cin, account);
        cout << "请输入密码: ";
        getline(cin, password);

        for (auto& c : cards) {
            if (c.getAccount() == account && c.checkPassword(password)) {
                currentCard = &c;
                writeLog("登录成功: " + c.getCardId());
                cout << "登录成功！" << endl;
                return true;
            }
        }
        writeLog("登录失败: " + account);
        cout << "账户或密码错误！" << endl;
        return false;
    }

    void queryBalance() const {
        if (!currentCard) {
            cout << "请先登录！" << endl;
            return;
        }
        currentCard->displayDetail();
    }

    void recharge() {
        if (!currentCard) {
            cout << "请先登录！" << endl;
            return;
        }
        double amount;
        cout << "请输入充值金额: ";
        cin >> amount;
        if (amount <= 0) {
            cout << "充值金额必须大于0！" << endl;
            return;
        }
        currentCard->recharge(amount);
        writeLog("充值: " + currentCard->getCardId() + " 金额: " + to_string(amount));
        cout << "充值成功！当前余额: " << currentCard->getBalance() << " 元" << endl;
    }

    void consume() {
        if (!currentCard) {
            cout << "请先登录！" << endl;
            return;
        }
        double amount;
        cout << "请输入消费金额: ";
        cin >> amount;
        if (amount <= 0) {
            cout << "消费金额必须大于0！" << endl;
            return;
        }
        if (currentCard->consume(amount)) {
            writeLog("消费: " + currentCard->getCardId() + " 金额: " + to_string(amount));
            cout << "消费成功！当前余额: " << currentCard->getBalance() << " 元" << endl;
            if (currentCard->checkLowBalance()) {
                cout << "提醒：余额不足，请及时充值！" << endl;
            }
        } else {
            writeLog("消费失败(余额不足): " + currentCard->getCardId() + " 金额: " + to_string(amount));
            cout << "余额不足，消费失败！" << endl;
        }
    }

    void autoSettlement() {
        if (!currentCard) {
            cout << "请先登录！" << endl;
            return;
        }
        double amount;
        cout << "请输入自动结算金额: ";
        cin >> amount;
        if (amount <= 0) {
            cout << "结算金额必须大于0！" << endl;
            return;
        }
        if (currentCard->getBalance() >= amount) {
            currentCard->consume(amount);
            writeLog("自动结算: " + currentCard->getCardId() + " 金额: " + to_string(amount));
            cout << "自动结算成功！剩余余额: " << currentCard->getBalance() << " 元" << endl;
        } else {
            cout << "余额不足，无法自动结算！" << endl;
        }
    }

    void changePassword() {
        if (!currentCard) {
            cout << "请先登录！" << endl;
            return;
        }
        string oldPwd, newPwd;
        cout << "请输入原密码: ";
        cin.ignore();
        getline(cin, oldPwd);
        if (!currentCard->checkPassword(oldPwd)) {
            cout << "原密码错误！" << endl;
            return;
        }
        cout << "请输入新密码: ";
        getline(cin, newPwd);
        if (newPwd.length() < 6) {
            cout << "密码长度至少6位！" << endl;
            return;
        }
        currentCard->setPassword(newPwd);
        writeLog("修改密码: " + currentCard->getCardId());
        cout << "密码修改成功！" << endl;
    }

    void logout() {
        if (currentCard) {
            writeLog("登出: " + currentCard->getCardId());
            currentCard = nullptr;
            cout << "已登出！" << endl;
        }
    }

    void displayAll() const {
        if (cards.empty()) {
            cout << "暂无卡信息！" << endl;
            return;
        }
        cout << left << setw(12) << "卡号" << setw(12) << "持卡人" << setw(12) << "账户"
             << setw(12) << "密码" << setw(10) << "余额" << endl;
        cout << string(58, '-') << endl;
        for (const auto& c : cards) {
            c.display();
        }
    }

    void exportToFile() const {
        string exportName;
        cout << "请输入导出文件名: ";
        cin.ignore();
        getline(cin, exportName);
        ofstream out(exportName);
        if (!out) {
            cout << "导出失败！" << endl;
            return;
        }
        for (const auto& c : cards) {
            out << c << endl;
        }
        out.close();
        cout << "导出成功！" << endl;
    }

    void importFromFile() {
        string importName;
        cout << "请输入导入文件名: ";
        cin.ignore();
        getline(cin, importName);
        ifstream in(importName);
        if (!in) {
            cout << "导入失败！" << endl;
            return;
        }
        int count = 0;
        Card c;
        while (in >> c) {
            cards.push_back(c);
            count++;
        }
        in.close();
        cout << "导入成功！共导入 " << count << " 条记录。" << endl;
    }

    void backup() const {
        string backupName = filename + ".bak";
        ofstream out(backupName);
        if (!out) {
            cout << "备份失败！" << endl;
            return;
        }
        for (const auto& c : cards) {
            out << c << endl;
        }
        out.close();
        cout << "备份成功！" << endl;
    }

    void viewTransactionLog() const {
        ifstream in(logFilename);
        if (!in) {
            cout << "暂无交易日志！" << endl;
            return;
        }
        cout << "\n======== 交易日志 ========" << endl;
        string line;
        int count = 0;
        while (getline(in, line)) {
            cout << line << endl;
            count++;
            if (count >= 20) {
                cout << "... (仅显示最近20条)" << endl;
                break;
            }
        }
        in.close();
    }

    void statistics() const {
        if (cards.empty()) {
            cout << "暂无卡信息！" << endl;
            return;
        }
        double totalBalance = 0;
        int lowBalanceCount = 0;
        map<string, int> holderCount;
        for (const auto& c : cards) {
            totalBalance += c.getBalance();
            if (c.checkLowBalance()) lowBalanceCount++;
            holderCount[c.getHolder()]++;
        }
        cout << "\n一卡通统计：" << endl;
        cout << "卡总数: " << cards.size() << endl;
        cout << "总余额: " << totalBalance << " 元" << endl;
        cout << "平均余额: " << totalBalance / cards.size() << " 元" << endl;
        cout << "余额不足卡数: " << lowBalanceCount << endl;
    }

    void saveToFile() const {
        ofstream out(filename);
        if (!out) {
            cout << "保存文件失败！" << endl;
            return;
        }
        for (const auto& c : cards) {
            out << c << endl;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) return;
        cards.clear();
        Card c;
        while (in >> c) {
            cards.push_back(c);
        }
        in.close();
    }
};

void showAbout() {
    cout << "\n======== 关于 ========" << endl;
    cout << "校园一卡通管理程序 v1.0" << endl;
    cout << "作者：C++课程设计" << endl;
    cout << "功能：注册、登录、充值、消费、自动结算、日志" << endl;
    cout << "======================" << endl;
}

void showHelp() {
    cout << "\n======== 使用帮助 ========" << endl;
    cout << "1. 先注册或登录后才能进行余额查询、充值、消费" << endl;
    cout << "2. 示例账户: zs001/123456, ls002/123456" << endl;
    cout << "3. 余额低于20元时会提示余额不足" << endl;
    cout << "==========================" << endl;
}

void showMenu() {
    cout << "\n======== 校园一卡通管理程序 ========" << endl;
    cout << "1. 注册" << endl;
    cout << "2. 登录" << endl;
    cout << "3. 余额查询" << endl;
    cout << "4. 充值" << endl;
    cout << "5. 消费" << endl;
    cout << "6. 自动结算" << endl;
    cout << "7. 修改密码" << endl;
    cout << "8. 登出" << endl;
    cout << "9. 显示所有卡信息(管理员)" << endl;
    cout << "10. 统计信息" << endl;
    cout << "11. 导出卡信息" << endl;
    cout << "12. 导入卡信息" << endl;
    cout << "13. 备份数据" << endl;
    cout << "14. 查看交易日志" << endl;
    cout << "15. 添加示例数据" << endl;
    cout << "16. 查看帮助" << endl;
    cout << "17. 关于" << endl;
    cout << "0. 退出系统" << endl;
    cout << "=====================================" << endl;
    cout << "请选择操作: ";
}

int main() {
    CardSystem system;
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: system.registerCard(); break;
            case 2: system.login(); break;
            case 3: system.queryBalance(); break;
            case 4: system.recharge(); break;
            case 5: system.consume(); break;
            case 6: system.autoSettlement(); break;
            case 7: system.changePassword(); break;
            case 8: system.logout(); break;
            case 9: system.displayAll(); break;
            case 10: system.statistics(); break;
            case 11: system.exportToFile(); break;
            case 12: system.importFromFile(); break;
            case 13: system.backup(); break;
            case 14: system.viewTransactionLog(); break;
            case 15: system.addSampleData(); break;
            case 16: showHelp(); break;
            case 17: showAbout(); break;
            case 0: cout << "感谢使用，再见！" << endl; break;
            default: cout << "无效选择，请重新输入！" << endl;
        }
    } while (choice != 0);

    return 0;
}
