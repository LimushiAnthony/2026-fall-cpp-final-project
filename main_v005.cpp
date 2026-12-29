#include <bits\stdc++.h>
#include <algorithm>
#include <windows.h>
#include <ctype.h>
#include <vector>
#include <conio.h>
using namespace std;

struct Node{
	char domain[1000];
	char score[1000];
	int date_year; int date_month; int date_day;
	char first_name[1000];
	char last_name[1000];
	Node* next;
};
void clearScreen() {
#ifdef _WIN32
    system("cls");      // Windows
#else
    system("clear");    // Linux / macOS
#endif
}
void waitAnyKey() {
    _getch();
}
int getValidInt(int min, int max) {
    int num;
    char ch;
    while (1) {
        if (scanf("%d", &num) != 1) {
            printf("输入非法！请输入 [%d, %d] 之间的整数: ", min, max);
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }
        int invalidSuffix = 0;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            if (!isspace((unsigned char)ch)) {
                invalidSuffix = 1;
            }
        }
        if (invalidSuffix) {
            printf("输入包含非法字符！请输入纯整数: ");
            continue;
        }
        if (num < min || num > max) {
            printf("数值越界！请输入 [%d, %d] 之间的整数: ", min, max);
            continue;
        }

        return num;
    }
}
int readMenuInt(int min, int max) {
    int x;
    while (true) {
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (x >= min && x <= max) return x;
            cout << "输入越界，请重新输入 [" << min << "," << max << "]: ";
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "输入非法，请重新输入整数: ";
        }
    }
}
void swapNodeData(Node* a, Node* b) {
        char tmp[1000];

        strcpy(tmp, a->domain);     strcpy(a->domain, b->domain);       strcpy(b->domain, tmp);
        strcpy(tmp, a->score);      strcpy(a->score, b->score);         strcpy(b->score, tmp);
        strcpy(tmp, a->first_name); strcpy(a->first_name, b->first_name); strcpy(b->first_name, tmp);
        strcpy(tmp, a->last_name);  strcpy(a->last_name, b->last_name); strcpy(b->last_name, tmp);

        int t;
        t = a->date_year;  a->date_year  = b->date_year;  b->date_year  = t;
        t = a->date_month; a->date_month = b->date_month; b->date_month = t;
        t = a->date_day;   a->date_day   = b->date_day;   b->date_day   = t;
    }
class LinkedList {
	private:
		Node* head;
		
	public:
		LinkedList(): head(NULL) {}
		~LinkedList() {
			while(head != NULL){
				Node* temp = head;
				head = head->next;
				delete temp;
			}
		}
	int countNodes(){
        int n = 0;
        for (Node* p = head; p != NULL; p = p->next) n++;
        return n;
    }
	void init(){
		while (1){
			clearScreen();
			cout << "\n=======欢迎来到运动员成绩系统=======\n";
			cout << "1. 录入成绩\n"; 
			cout << "2. 查询成绩\n"; 
			cout << "3. 删除成绩\n"; 
			cout << "4. 成绩排序\n"; 
			cout << "5. 导入数据\n"; 
			cout << "6. 导出数据\n"; 
			cout << "0. 退出系统\n";
			int method = readMenuInt(0, 6);
			switch (method){
				case 1: insert(); break;
				case 2: search(); break;
				case 3: remove(); break;
				case 4: arrange(); break; 
				case 5: import(); break; 
				case 6: exportFile(); break;
				case 0: exit(0);
				default: cout << "输入有误，请重新选择！\n"; Sleep(1000); 
			}
		}
	}
	void search(){
		while (1){
			clearScreen();
			cout << "\n=======运动员查询系统=======\n";
			cout << "1. 按运动员项目查询\n"; 
			cout << "2. 按运动员名称查询\n"; 
			cout << "3. 按运动员成绩查询\n"; 
			cout << "4. 按运动员成绩取得日期查询\n"; 
			cout << "5. 输出全部成绩\n"; 
			cout << "0. 返回主菜单\n";
			int method = readMenuInt(0, 5);
			switch (method) {
				case 1: searchByDomain(); break;
				case 2: searchByName(); break;
				case 3: searchByScore(); break;
				case 4: searchByDate(); break;
				case 5: searchByAll(); break;
				case 0: return;
				default: cout << "输入有误，请重新选择！\n"; Sleep(1000); 
			}
		}
	}
	void insert(){
		while(1){
			clearScreen();
			cout << "\n=======运动员成绩录入系统=======\n";
			cout << "***注意，所有录入不可使用空格换行***\n";
			cout << "1. 尾端插入\n";
			cout << "2. 头部插入\n";
			cout << "3. 中间插入\n";
			cout << "0. 返回主菜单\n";
			int method = readMenuInt(0, 3);
			switch(method){
				case 1: insertTail(); break;
				case 2: insertHead(); break;
				case 3: insertMid(); break;
				case 0: return;
				default: cout << "输入有误，请重新选择！\n"; Sleep(1000); 
			} 
		}
	}
	void remove(){
		while(1){
			clearScreen();
			cout << "\n=======运动员成绩删除系统=======\n";
			cout << "1. 按序号删除\n";
			cout << "2. 批量删除\n";
			cout << "0. 返回主菜单\n";
			int method = readMenuInt(0, 2);
			switch(method){
				case 1: removeSingle(); break;
				case 2: removeMulti(); break;
				case 0: return;
				default: cout << "输入有误，请重新选择！\n"; Sleep(1000); 
			} 
		}
	}
	void arrange(){
        clearScreen();
        cout << "\n=======运动员成绩排序系统=======\n";
        cout << "1. 按年份排序\n";
        cout << "2. 按姓排序\n";
        cout << "3. 按领域排序\n";
        cout << "4. 按2->1->3顺序排好后删除重复数据\n";
        cout << "0. 返回主菜单\n";
        int method = readMenuInt(0, 4);
        switch (method){
				case 1: arrangeYear(); break;
				case 2: arrangeName(); break;
				case 3: arrangeDomain(); break;
				case 4: arrangeAll(); break; 
				case 0: return;
				default: cout << "输入有误，请重新选择！\n"; Sleep(1000); 
		}
        cout << "\n排序完成！\n";
        Node* p = head;
        int idx = 1;
        while (p != NULL) {
            printf("[%d] ", idx++);
            printAthlete(p);
            p = p->next;
        }
        cout << "按任意键返回\n";
        waitAnyKey();
	}
	void import() {
	    string filename;
	    cout << "请输入要导入的文件路径（直接回车用默认 init_athletes_data.csv）: ";
	    if (!getline(cin, filename)) {
	        cin.clear();
	        filename = "";
	    }
	    if (filename.empty()) filename = "init_athletes_data.csv";
	
	    int n = importFromFile(filename);
	    if (n == -1)      cout << "文件不存在或无法打开，请检查路径。\n";
	    else if (n == 0)  cout << "文件为空或全部记录非法。\n";
	    cout << "按任意键返回"; 
	    waitAnyKey();
	}
	void exportFile() {
        if (head == NULL) {
            cout << "当前无运动员成绩，无法导出！\n";
            cout << "按任意键返回\n"; 
            waitAnyKey();
            return;
        }

        string filename;
        cout << "请输入要导出的文件路径（直接回车用默认 athletes_export.csv）: ";
        if (!getline(cin, filename)) {
            cin.clear();
            filename = "";
        }
        if (filename.empty()) filename = "athletes_export.csv";
        cout << "1. 覆盖写入   2. 追加写入\n请选择: ";
        int mode = getValidInt(1, 2);

        int n = exportToFile(filename, mode == 2);
        if (n == -1) {
            cout << "导出失败，请检查路径权限。\n";
        } else if (n == 0) {
            cout << "链表为空，未导出任何数据。\n";
        }
        cout << "按任意键返回\n"; 
        waitAnyKey();
    }
    int importFromFile(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin.is_open()) {
            cout << "无法打开文件: " << filename << "\n";
            return -1;
        }

        string line;
        int lineNo = 0, imported = 0, skipped = 0;
        while (getline(fin, line)) {
            lineNo++;
			if (!line.empty() && line[line.size() - 1] == '\r') {
			    line.erase(line.size() - 1);
			}
            if (line.empty() || line[0] == '#') continue;
            stringstream ss(line);
            string domain, score, first, last;
            int year = 0, month = 0, day = 0;
            if (!(getline(ss, domain, ',') &&
                  getline(ss, score, ',') &&
                  (ss >> year) && ss.get() &&
                  (ss >> month) && ss.get() &&
                  (ss >> day) && ss.get() &&
                  getline(ss, first, ',') &&
                  getline(ss, last))) {
                cout << "第 " << lineNo << " 行格式错误，已跳过\n";
                skipped++;
                continue;
            }
            if (domain.empty() || score.empty() || first.empty() || last.empty()) {
                cout << "第 " << lineNo << " 行有字段为空，已跳过\n";
                skipped++;
                continue;
            }
            if (year < 1800 || year > 2030) {
                cout << "第 " << lineNo << " 行年份越界，已跳过\n";
                skipped++;
                continue;
            }
            if (month < 1 || month > 12) {
                cout << "第 " << lineNo << " 行月份非法，已跳过\n";
                skipped++;
                continue;
            }
            int maxDay;
            switch (month) {
                case 1: case 3: case 5: case 7: case 8: case 10: case 12: maxDay = 31; break;
                case 4: case 6: case 9: case 11: maxDay = 30; break;
                case 2: {
                    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
                    maxDay = leap ? 29 : 28;
                } break;
            }
            if (day < 1 || day > maxDay) {
                cout << "第 " << lineNo << " 行日期非法，已跳过\n";
                skipped++;
                continue;
            }
            Node* node = new Node();
            strncpy(node->domain, domain.c_str(), sizeof(node->domain) - 1);
            node->domain[sizeof(node->domain) - 1] = '\0';
            strncpy(node->score, score.c_str(), sizeof(node->score) - 1);
            node->score[sizeof(node->score) - 1] = '\0';
            node->date_year  = year;
            node->date_month = month;
            node->date_day   = day;
            strncpy(node->first_name, first.c_str(), sizeof(node->first_name) - 1);
            node->first_name[sizeof(node->first_name) - 1] = '\0';
            strncpy(node->last_name, last.c_str(), sizeof(node->last_name) - 1);
            node->last_name[sizeof(node->last_name) - 1] = '\0';
            node->next = NULL;
            if (head == NULL) {
                head = node;
            } else {
                Node* cur = head;
                while (cur->next != NULL) cur = cur->next;
                cur->next = node;
            }
            imported++;
        }
        fin.close();
        cout << "\n导入完成: 成功 " << imported << " 条, 跳过 " << skipped << " 条\n";
        Sleep(1500);
        return imported;
    }
    int exportToFile(const string& filename, bool append = false) {
        if (head == NULL) {
            cout << "当前无运动员成绩，无法导出！\n";
            return 0;
        }
        ios::openmode mode = ios::out | (append ? ios::app : ios::trunc);
        ofstream fout(filename.c_str(), mode);
        if (!fout.is_open()) {
            cout << "无法写入文件: " << filename << "\n";
            return -1;
        }
        if (!append) {
            fout << "# 运动员成绩数据文件\n";
            fout << "domain,score,year,month,day,first_name,last_name\n";
        }

        int exported = 0;
        for (Node* p = head; p != NULL; p = p->next) {
            fout << p->domain   << ','
                 << p->score    << ','
                 << p->date_year  << ','
                 << p->date_month << ','
                 << p->date_day   << ','
                 << p->first_name << ','
                 << p->last_name  << '\n';
            exported++;
        }

        fout.close();
        cout << "\n导出完成: 共写出 " << exported << " 条记录到 " << filename << "\n";
        Sleep(1500);
        return exported;
    }
	void searchByDomain() {
		if (head == NULL){
			cout << "当前无运动员成绩！\n";
			cout << "按任意键返回\n";
			waitAnyKey();
			return;
		}
		char targetDomain[1000];
		cout << "请输入要查询的领域: ";
		scanf("%s", targetDomain);
		Node* p = head;
		int count = 0, id = 0;
		while(p != NULL){
			id++;
			if (strcmp(p->domain, targetDomain) == 0){
				printf("[%d] ", id); 
				printAthlete(p);
				count++;
			}
			p = p->next;
		}
		if(count == 0) {
			printf("未找到领域为 [%s] 的运动员！\n", targetDomain);
		} else {
			printf("查询完成，共找到 %d 名匹配的运动员。\n", count);
		}
		cout << "按任意键返回\n";
		waitAnyKey();
	}
	void searchByName(){
		if (head == NULL){
			cout << "当前无运动员成绩！\n";
			cout << "按任意键返回\n";
			waitAnyKey();
			return ;
		}
		char targetName[1000];
		cout << "请输入要查询的姓/名: ";
		scanf("%s", targetName);
		Node* p = head;
		int count = 0, id = 0;
		while(p != NULL){
			id++;
			if (strcmp(p->first_name, targetName) == 0 || strcmp(p->last_name, targetName) == 0){
				printf("[%d] ", id); 
				printAthlete(p);
				count++;
			}
			p = p->next;
		}
		if(count == 0) {
			printf("未找到姓名为 [%s] 的运动员！\n", targetName);
		} else {
			printf("查询完成，共找到 %d 名匹配的运动员。\n", count);
		}
		cout << "按任意键返回\n";
		waitAnyKey();
	}
	void searchByScore() {
		if (head == NULL){
			cout << "当前无运动员成绩！\n";
			cout << "按任意键返回\n";
			waitAnyKey();
			return ;
		}
		char targetScore[1000];
		cout << "请输入要查询的成绩: ";
		scanf("%s", targetScore);
		Node* p = head;
		int count = 0, id = 0;
		while(p != NULL){
			id++;
			if (strcmp(p->score, targetScore) == 0){
				printf("[%d] ", id); 
				printAthlete(p);
				count++;
			}
			p = p->next;
		}
		if(count == 0) {
			printf("未找到成绩为 [%s] 的运动员！\n", targetScore);
		} else {
			printf("查询完成，共找到 %d 名匹配的运动员。\n", count);
		}
		cout << "按任意键返回\n";
		waitAnyKey();
	}
	void searchByDate() {
		if (head == NULL){
			cout << "当前无运动员成绩！\n";
			cout << "按任意键返回\n";
			waitAnyKey();
			return ;
		}
		int targetYear, targetMonth, targetDay;
		printf("请输入要查询的年份：");
		targetYear = getValidInt(1800, 2030);
		printf("请输入要查询的月份：（不需要请输入0）");
		targetMonth = getValidInt(0, 12);
		bool statusMonth = targetMonth, statusDay = 0; 
		if(statusMonth){
			printf("请输入要查询的日期：（不需要请输入0）");
			switch (targetMonth){
				case 1: case 3: case 5: case 7: case 8: case 10:
				case 12: targetDay = getValidInt(0, 31); break;
				case 4: case 6: case 9:
				case 11: targetDay = getValidInt(0, 30); break;
				case 2: 
					if(targetYear % 4 == 0 && targetYear % 100 != 0) {
						targetDay = getValidInt(0, 29); break;
					} else if (targetYear % 400 == 0) {
						targetDay = getValidInt(0, 29); break;
					} else {
						targetDay = getValidInt(0, 28); break;
					}
			}
			statusDay = targetDay;
		}
		Node* p = head;
		int count = 0, id = 0;
		if (statusMonth == 0){
			while(p != NULL){
				id++;
				if (p->date_year == targetYear){
					printf("[%d] ", id); 
					printAthlete(p);
					count++;
				}
				p = p->next;
			}
			if(count == 0) {
				printf("未找到成绩取得年份为 [%d] 的运动员！\n", targetYear);
			} else {
				printf("查询完成，共找到 %d 名匹配的运动员。\n", count);
			}
		} else if (statusDay == 0){
			while(p != NULL){
				id++;
				if (p->date_year == targetYear && p->date_month == targetMonth){
					printf("[%d] ", id); 
					printAthlete(p);
					count++;
				}
				p = p->next;
			}
			if(count == 0) {
				printf("未找到成绩取得年月为 [%d]/[%d] 的运动员！\n", targetYear, targetMonth);
			} else {
				printf("查询完成，共找到 %d 名匹配的运动员。\n", count);
			}
		} else {
			while(p != NULL){
				id++;
				if (p->date_year == targetYear && p->date_month == targetMonth && p->date_day == targetDay){
					printf("[%d] ", id); 
					printAthlete(p);
					count++;
				}
				p = p->next;
			}
			if(count == 0) {
				printf("未找到成绩取得日期为 [%d]/[%d]/[%d] 的运动员！\n", targetYear, targetMonth, targetDay);
			} else {
				printf("查询完成，共找到 %d 名匹配的运动员。\n", count);
			}
		}
		cout << "按任意键返回\n";
		waitAnyKey();
	}
	void searchByAll() {
		if (head == NULL){
			cout << "当前无运动员成绩！\n";
			cout << "按任意键返回\n";
			waitAnyKey();
			return;
		}
		Node* p = head;
		int count = 0;
		while(p != NULL){
			count++;
			printf("[%d] ", count); 
			printAthlete(p);
			p = p->next;
		}
		printf("查询完成，共找到 %d 名匹配的运动员。\n", count);
		cout << "按任意键返回\n";
		waitAnyKey();
	}
	Node* insertPublic(){
		char domainNew[1000];
		char scoreNew[1000];
		int date_yearNew; int date_monthNew; int date_dayNew;
		char first_nameNew[1000];
		char last_nameNew[1000];
		Node* node = new Node();
		printf("请输入运动员领域：");
		cin >> domainNew;
		strcpy(node->domain, domainNew);
		printf("请输入运动员成绩：");
		cin >> scoreNew;
		strcpy(node->score, scoreNew);
		printf("请输入运动员取得该成绩所处年份：");
		date_yearNew = getValidInt(1800, 2030);
		node->date_year = date_yearNew;
		printf("请输入运动员取得该成绩所处月份：");
		date_monthNew = getValidInt(1, 12);
		node->date_month = date_monthNew;
		printf("请输入运动员取得该成绩所处日期：");
		switch (date_monthNew){
				case 1: case 3: case 5: case 7: case 8: case 10:
				case 12: date_dayNew = getValidInt(0, 31); break;
				case 4: case 6: case 9:
				case 11: date_dayNew = getValidInt(0, 30); break;
				case 2: 
					if(date_yearNew % 4 == 0 && date_yearNew % 100 != 0) {
						date_dayNew = getValidInt(0, 29); break;
					} else if (date_yearNew % 400 == 0) {
						date_dayNew = getValidInt(0, 29); break;
					} else {
						date_dayNew = getValidInt(0, 28); break;
					}
		}
		node->date_day = date_dayNew;
		printf("请输入运动员的姓氏：");
		cin >> first_nameNew;
		strcpy(node->first_name, first_nameNew);
		printf("请输入运动员的名字：");
		cin >> last_nameNew;
		strcpy(node->last_name, last_nameNew);
		node->next = NULL;
		return node;
	} 
	void insertTail(){
		Node* node = insertPublic();
		if (head == NULL){
			node->next = head;
			head = node;
			cout << "成功插入！\n";
			Sleep(1000); 
			return;
		}
		Node* cur = head;
		while (cur->next != NULL) cur = cur->next;
		cur->next = node;
		cout << "成功插入！\n";
		Sleep(1000); 
	}
	void insertHead(){
		Node* node = insertPublic();
		if (head == NULL){
			node->next = head;
			head = node;
			cout << "成功插入！\n";
			Sleep(1000); 
			return;
		}
		node->next = head;
		head = node;
		cout << "成功插入！\n"; 
		Sleep(1000);
	}
	void insertMid(){
		int pos; 
		printf("你希望该成绩插入在第几个序号后（第一个数据为1）："); cin >> pos;
		Node* node = insertPublic();
		if (pos == 0) {
			node->next = head;
			head = node;
			return;
		}
		Node* cur = head;
		for (int i = 0; i < pos-1 && cur != NULL; i++){
			cur = cur->next;
		}
		if (cur == NULL){
			delete node;
			printf("位置不存在，请重试"); 
			Sleep(1000); 
			return;
		}
		node->next = cur->next;
		cur->next = node;
		cout << "成功插入！";
		Sleep(1000); 
	}
	void removeSingle() {
	    if (head == NULL) {
	        cout << "当前无运动员成绩！\n";
	        cout << "按任意键返回\n";
	        waitAnyKey();
	        return;
	    }
	    printf("你希望删除第几号成绩：");
	    int pos = getValidInt(1, 10000000);
	
	    if (pos == 1) {
	        Node* temp = head;
	        head = head->next;
	        delete temp;
	        cout << "成功删除！\n";
	        Sleep(1000);
	        return;
	    }
	    Node* prev = head;
	    for (int i = 1; i < pos - 1 && prev->next != NULL; i++) {
	        prev = prev->next;
	    }
	    if (prev->next == NULL) {
	        cout << "序号不存在！\n";
	        Sleep(1000);
	        return;
	    }
	    Node* temp = prev->next;
	    prev->next = temp->next;
	    delete temp;
	    cout << "成功删除！\n";
	    Sleep(1000);
	}
	void removeMulti(){
		if (head == NULL){
			cout << "当前无运动员成绩！\n";
			cout << "按任意键返回\n";
			waitAnyKey();
			return ;
		}
		while(1){
			clearScreen();
			cout << "\n=======批量删除=======\n";
			cout << "1. 按领域删除\n";
			cout << "2. 按年份删除\n";
			cout << "3. 按名字删除\n";
			cout << "4. 清空数据\n"; 
			cout << "0. 返回主菜单\n";
			int method = readMenuInt(0, 4);
			switch(method){
				case 1: removeMultiDomain(); break;
				case 2: removeMultiYear(); break;
				case 3: removeMultiName(); break;
				case 4: removeAll(); break;
				case 0: return;
				default: cout << "输入有误，请重新选择！\n"; Sleep(1000); 
			} 
		}
	}
	void removeMultiYear() {
	    if (head == NULL) {
	        cout << "当前无运动员成绩！\n";
	        cout << "按任意键返回\n";
	        waitAnyKey();
	        return;
	    }
	    printf("你希望删除哪个年份的成绩：");
	    int targetYear = getValidInt(1800, 2030);
	    int count = 0;
	    Node* prev = NULL;
	    Node* cur = head;
	    while (cur != NULL) {
	        if (cur->date_year == targetYear) {
	            Node* temp = cur;
	            if (prev == NULL) head = cur->next;
	            else prev->next = cur->next;
	            cur = cur->next;
	            delete temp;
	            count++;
	        } else {
	            prev = cur; 
	            cur = cur->next;
	        }
	    }
	
	    if (count == 0) {
	        cout << "未找到对应运动员成绩，请重试！\n";
	    } else {
	        printf("成功删除 [%d] 条成绩\n", count);
	    }
	    Sleep(1000);
	}
	void removeMultiDomain(){
		if (head == NULL) {
	        cout << "当前无运动员成绩！\n";
	        cout << "按任意键返回\n";
	        int a; cin >> a;
	        return;
	    }
	    printf("你希望删除哪个领域的成绩：");
	    char targetDomain[1000]; scanf("%s", targetDomain);
	    int count = 0;
	    Node* prev = NULL;
	    Node* cur = head;
	    while (cur != NULL) {
	        if (strcmp(cur->domain, targetDomain) == 0) {
	            Node* temp = cur;
	            if (prev == NULL) head = cur->next;
	            else prev->next = cur->next;
	            cur = cur->next;
	            delete temp;
	            count++;
	        } else {
	            prev = cur; 
	            cur = cur->next;
	        }
	    }
	
	    if (count == 0) {
	        cout << "未找到对应运动员成绩，请重试！\n";
	    } else {
	        printf("成功删除 [%d] 条成绩\n", count);
	    }
	    Sleep(1000);
	}
	void removeMultiName(){
		if (head == NULL){
			cout << "当前无运动员成绩！\n";
			cout << "按任意键返回\n";
			waitAnyKey();
			return ;
		}
		char targetName[1000]; int method; int count = 0; 
		printf("你希望删除哪个人物的成绩："); 
		scanf("%s", targetName);
		printf("该名字是姓/名？：(1/2)"); 
		method = getValidInt(1, 2);
		Node* prev = NULL;
	    Node* cur = head;
	    while (cur != NULL) {
	        if (method == 1 ? strcmp(cur->first_name, targetName) == 0
                            : strcmp(cur->last_name, targetName) == 0) {
	            Node* temp = cur;
	            if (prev == NULL) head = cur->next;
	            else prev->next = cur->next;
	            cur = cur->next;
	            delete temp;
	            count++;
	        } else {
	            prev = cur; 
	            cur = cur->next;
	        }
	    }
		if (count == 0){
			cout << "未找到对应运动员成绩，请重试！\n";
			Sleep(1000);
			return ;
		}
		printf("成功删除 [%d] 条成绩\n", count);
		Sleep(1000);
	}
	void removeAll(){
		while(head != NULL){
			Node* temp = head;
			head = head->next;
			delete temp;
		}
		cout << "成功清空\n";
		Sleep(1000); 
	}
	void arrangeYear(){
		cout << "请选择 1.升序/2.降序：";
        int order = getValidInt(1, 2);
        bool asc = (order == 1);
        if (head == NULL || head->next == NULL) {
        	if(head == NULL) cout << "当前无运动员成绩！\n";
			return;
		}
        for (Node* i = head; i != NULL; i = i->next) {
            for (Node* j = i->next; j != NULL; j = j->next) {
                bool needSwap = false;
                if (i->date_year != j->date_year)
                    needSwap = asc ? (i->date_year > j->date_year) : (i->date_year < j->date_year);
                else if (i->date_month != j->date_month)
                    needSwap = asc ? (i->date_month > j->date_month) : (i->date_month < j->date_month);
                else if (i->date_day != j->date_day)
                    needSwap = asc ? (i->date_day > j->date_day) : (i->date_day < j->date_day);

                if (needSwap) swapNodeData(i, j);
            }
        }
    }
    void arrangeName(){
    	cout << "请选择 1.升序/2.降序：";
        int order = getValidInt(1, 2);
        bool asc = (order == 1);
        if (head == NULL || head->next == NULL) {
        	if(head == NULL) cout << "当前无运动员成绩！\n";
			return;
		}
        for (Node* i = head; i != NULL; i = i->next) {
            for (Node* j = i->next; j != NULL; j = j->next) {
                int c = strcmp(i->first_name, j->first_name);
                if (c == 0) c = strcmp(i->last_name, j->last_name);

                bool needSwap = asc ? (c > 0) : (c < 0);
                if (needSwap) swapNodeData(i, j);
            }
        }
    }
    void arrangeDomain(){
    	cout << "请选择 1.升序/2.降序：";
        int order = getValidInt(1, 2);
        bool asc = (order == 1);
        if (head == NULL || head->next == NULL) {
        	if(head == NULL) cout << "当前无运动员成绩！\n";
			return;
		}
        for (Node* i = head; i != NULL; i = i->next) {
            for (Node* j = i->next; j != NULL; j = j->next) {
                int c = strcmp(i->domain, j->domain);
                bool needSwap = asc ? (c > 0) : (c < 0);
                if (needSwap) swapNodeData(i, j);
            }
        }
    }
    bool isSameRecord(Node* a, Node* b){
        if (a == NULL || b == NULL) return false;
        return strcmp(a->domain, b->domain) == 0 &&
               strcmp(a->score, b->score) == 0 &&
               a->date_year == b->date_year &&
               a->date_month == b->date_month &&
               a->date_day == b->date_day &&
               strcmp(a->first_name, b->first_name) == 0 &&
               strcmp(a->last_name, b->last_name) == 0;
    }
    int removeDuplicates() {
        if (head == NULL || head->next == NULL) return 0;
        int removed = 0;
        Node* cur = head;
        while (cur != NULL) {
            Node* prev = cur;
            Node* p = cur->next;
            while (p != NULL) {
                if (isSameRecord(cur, p)) {
                    prev->next = p->next;
                    Node* temp = p;
                    p = p->next;
                    delete temp;
                    removed++;
                } else {
                    prev = p;
                    p = p->next;
                }
            }
            cur = cur->next;
        }
        return removed;
    }
    void arrangeAll(){
    	if (head == NULL || head->next == NULL) {
        	if(head == NULL) cout << "当前无运动员成绩！\n";
			return;
		}
		clearScreen();
		printf("现在进行姓排序：\n");
		arrangeName(); 
		clearScreen();
    	printf("现在进行年份排序：\n"); 
		arrangeYear(); 
		clearScreen();
		printf("现在进行领域排序：\n");
		arrangeDomain();
		clearScreen();
		printf("现在进行重复数据删除：\n");
        int removed = removeDuplicates();
        printf("去重完成，共删除 [%d] 条重复记录，当前共 [%d] 条。\n",
               removed, countNodes());
        Sleep(1500);
        clearScreen();
	}
	void printAthlete(Node* p){
		if (p == NULL) return;
		printf("姓名：%s %s，领域：%s，成绩：%s，达成日期：%d/%d/%d\n",
		p->last_name, p->first_name, p->domain, p->score, p->date_year, p->date_month, p->date_day);
	}
};
	
int main()
{
	LinkedList list;
	list.importFromFile("init_athletes_data.csv"); 
	list.init();
	return 0;
}
