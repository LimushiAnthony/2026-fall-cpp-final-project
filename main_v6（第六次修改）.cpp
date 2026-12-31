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
            printf("����Ƿ��������� [%d, %d] ֮�������: ", min, max);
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
            printf("��������Ƿ��ַ��������봿����: ");
            continue;
        }
        if (num < min || num > max) {
            printf("��ֵԽ�磡������ [%d, %d] ֮�������: ", min, max);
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
            cout << "����Խ�磬���������� [" << min << "," << max << "]: ";
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "����Ƿ�����������������: ";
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
			cout << "\n=======��ӭ�����˶�Ա�ɼ�ϵͳ=======\n";
			cout << "1. ¼��ɼ�\n"; 
			cout << "2. ��ѯ�ɼ�\n"; 
			cout << "3. ɾ���ɼ�\n"; 
			cout << "4. �ɼ�����\n"; 
			cout << "5. ��������\n"; 
			cout << "6. ��������\n"; 
			cout << "7. �޸ĳɼ�\n";
			cout << "0. �˳�ϵͳ\n";
			int method = readMenuInt(0, 7);
			switch (method){
				case 1: insert(); break;
				case 2: search(); break;
				case 3: remove(); break;
				case 4: arrange(); break; 
				case 5: import(); break; 
				case 6: exportFile(); break;
				case 7: modify(); break;
				case 0: exit(0);
				default: cout << "��������������ѡ��\n"; Sleep(1000); 
			}
		}
	}
	void search(){
		while (1){
			clearScreen();
			cout << "\n=======�˶�Ա��ѯϵͳ=======\n";
			cout << "1. ���˶�Ա��Ŀ��ѯ\n"; 
			cout << "2. ���˶�Ա���Ʋ�ѯ\n"; 
			cout << "3. ���˶�Ա�ɼ���ѯ\n"; 
			cout << "4. ���˶�Ա�ɼ�ȡ�����ڲ�ѯ\n"; 
			cout << "5. ���ȫ���ɼ�\n"; 
			cout << "0. �������˵�\n";
			int method = readMenuInt(0, 5);
			switch (method) {
				case 1: searchByDomain(); break;
				case 2: searchByName(); break;
				case 3: searchByScore(); break;
				case 4: searchByDate(); break;
				case 5: searchByAll(); break;
				case 0: return;
				default: cout << "��������������ѡ��\n"; Sleep(1000); 
			}
		}
	}
	void insert(){
		while(1){
			clearScreen();
			cout << "\n=======�˶�Ա�ɼ�¼��ϵͳ=======\n";
			cout << "***ע�⣬����¼�벻��ʹ�ÿո���***\n";
			cout << "1. β�˲���\n";
			cout << "2. ͷ������\n";
			cout << "3. �м����\n";
			cout << "0. �������˵�\n";
			int method = readMenuInt(0, 3);
			switch(method){
				case 1: insertTail(); break;
				case 2: insertHead(); break;
				case 3: insertMid(); break;
				case 0: return;
				default: cout << "��������������ѡ��\n"; Sleep(1000); 
			} 
		}
	}
	void remove(){
		while(1){
			clearScreen();
			cout << "\n=======�˶�Ա�ɼ�ɾ��ϵͳ=======\n";
			cout << "1. �����ɾ��\n";
			cout << "2. ����ɾ��\n";
			cout << "0. �������˵�\n";
			int method = readMenuInt(0, 2);
			switch(method){
				case 1: removeSingle(); break;
				case 2: removeMulti(); break;
				case 0: return;
				default: cout << "��������������ѡ��\n"; Sleep(1000); 
			} 
		}
	}
	void arrange(){
        clearScreen();
        cout << "\n=======�˶�Ա�ɼ�����ϵͳ=======\n";
        cout << "1. ���������\n";
        cout << "2. ��������\n";
        cout << "3. ����������\n";
        cout << "4. ��2->1->3˳���źú�ɾ���ظ�����\n";
        cout << "0. �������˵�\n";
        int method = readMenuInt(0, 4);
        switch (method){
				case 1: arrangeYear(); break;
				case 2: arrangeName(); break;
				case 3: arrangeDomain(); break;
				case 4: arrangeAll(); break; 
				case 0: return;
				default: cout << "��������������ѡ��\n"; Sleep(1000); 
		}
        cout << "\n������ɣ�\n";
        Node* p = head;
        int idx = 1;
        while (p != NULL) {
            printf("[%d] ", idx++);
            printAthlete(p);
            p = p->next;
        }
        cout << "�����������\n";
        waitAnyKey();
	}
	void import() {
	    string filename;
	    cout << "������Ҫ������ļ�·����ֱ�ӻس���Ĭ�� init_athletes_data.csv��: ";
	    if (!getline(cin, filename)) {
	        cin.clear();
	        filename = "";
	    }
	    if (filename.empty()) filename = "init_athletes_data.csv";
	
	    int n = importFromFile(filename);
	    if (n == -1)      cout << "�ļ������ڻ��޷��򿪣�����·����\n";
	    else if (n == 0)  cout << "�ļ�Ϊ�ջ�ȫ����¼�Ƿ���\n";
	    cout << "�����������"; 
	    waitAnyKey();
	}
	void exportFile() {
        if (head == NULL) {
            cout << "��ǰ���˶�Ա�ɼ����޷�������\n";
            cout << "�����������\n"; 
            waitAnyKey();
            return;
        }

        string filename;
        cout << "������Ҫ�������ļ�·����ֱ�ӻس���Ĭ�� athletes_export.csv��: ";
        if (!getline(cin, filename)) {
            cin.clear();
            filename = "";
        }
        if (filename.empty()) filename = "athletes_export.csv";
        cout << "1. ����д��   2. ׷��д��\n��ѡ��: ";
        int mode = getValidInt(1, 2);

        int n = exportToFile(filename, mode == 2);
        if (n == -1) {
            cout << "����ʧ�ܣ�����·��Ȩ�ޡ�\n";
        } else if (n == 0) {
            cout << "����Ϊ�գ�δ�����κ����ݡ�\n";
        }
        cout << "�����������\n"; 
        waitAnyKey();
    }
    int importFromFile(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin.is_open()) {
            cout << "�޷����ļ�: " << filename << "\n";
            return -1;
        }

        string line;
        int lineNo = 0, imported = 0, skipped = 0;
        while (getline(fin, line)) {
            lineNo++;
			if (!line.empty() && line[line.size() - 1] == '\r') {
			    line.erase(line.size() - 1);
			}
            if (line.empty() || line[0] == '#' ||
                line.compare(0, 13, "domain,score,") == 0) continue;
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
                cout << "�� " << lineNo << " �и�ʽ����������\n";
                skipped++;
                continue;
            }
            if (domain.empty() || score.empty() || first.empty() || last.empty()) {
                cout << "�� " << lineNo << " �����ֶ�Ϊ�գ�������\n";
                skipped++;
                continue;
            }
            if (year < 1800 || year > 2030) {
                cout << "�� " << lineNo << " �����Խ�磬������\n";
                skipped++;
                continue;
            }
            if (month < 1 || month > 12) {
                cout << "�� " << lineNo << " ���·ݷǷ���������\n";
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
                cout << "�� " << lineNo << " �����ڷǷ���������\n";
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
        cout << "\n�������: �ɹ� " << imported << " ��, ���� " << skipped << " ��\n";
        Sleep(1500);
        return imported;
    }
    int exportToFile(const string& filename, bool append = false) {
        if (head == NULL) {
            cout << "��ǰ���˶�Ա�ɼ����޷�������\n";
            return 0;
        }
        ios::openmode mode = ios::out | (append ? ios::app : ios::trunc);
        ofstream fout(filename.c_str(), mode);
        if (!fout.is_open()) {
            cout << "�޷�д���ļ�: " << filename << "\n";
            return -1;
        }
        if (!append) {
            fout << "# �˶�Ա�ɼ������ļ�\n";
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
        cout << "\n�������: ��д�� " << exported << " ����¼�� " << filename << "\n";
        Sleep(1500);
        return exported;
    }
	void modify(){
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			waitAnyKey();
			return;
		}
		clearScreen();
		cout << "\n=======�˶�Ա�ɼ��޸�ϵͳ=======\n";
		Node* p = head;
		int idx = 1;
		while (p != NULL){
			printf("[%d] ", idx++);
			printAthlete(p);
			p = p->next;
		}
		printf("������Ҫ�޸ĵļ�¼��ţ�");
		int pos = getValidInt(1, countNodes());
		p = head;
		for (int i = 1; i < pos && p != NULL; i++){
			p = p->next;
		}
		if (p == NULL){
			cout << "��Ų����ڣ�\n";
			Sleep(1000);
			return;
		}
		cout << "��ǰ��¼��\n";
		printAthlete(p);
		printf("ȷ���޸ģ�(1=�޸ģ�0=ȡ��)��");
		int confirm = getValidInt(0, 1);
		if (confirm == 0){
			cout << "��ȡ���޸ġ�\n";
			Sleep(800);
			return;
		}
		char domainNew[1000];
		char scoreNew[1000];
		char first_nameNew[1000];
		char last_nameNew[1000];
		printf("�������µ�����");
		cin >> domainNew;
		printf("�������µĳɼ���");
		cin >> scoreNew;
		printf("�������µ���ݣ�");
		int yearNew = getValidInt(1800, 2030);
		printf("�������µ��·ݣ�");
		int monthNew = getValidInt(1, 12);
		printf("�������µ����ڣ�");
		int dayNew = 1;
		switch (monthNew){
			case 1: case 3: case 5: case 7: case 8: case 10:
			case 12: dayNew = getValidInt(1, 31); break;
			case 4: case 6: case 9:
			case 11: dayNew = getValidInt(1, 30); break;
			case 2: {
				bool leap = (yearNew % 4 == 0 && yearNew % 100 != 0) || (yearNew % 400 == 0);
				dayNew = getValidInt(1, leap ? 29 : 28);
			} break;
		}
		printf("�������µ����ϣ�");
		cin >> first_nameNew;
		printf("�������µ����֣�");
		cin >> last_nameNew;
		strncpy(p->domain, domainNew, sizeof(p->domain) - 1);
		p->domain[sizeof(p->domain) - 1] = '\0';
		strncpy(p->score, scoreNew, sizeof(p->score) - 1);
		p->score[sizeof(p->score) - 1] = '\0';
		p->date_year = yearNew;
		p->date_month = monthNew;
		p->date_day = dayNew;
		strncpy(p->first_name, first_nameNew, sizeof(p->first_name) - 1);
		p->first_name[sizeof(p->first_name) - 1] = '\0';
		strncpy(p->last_name, last_nameNew, sizeof(p->last_name) - 1);
		p->last_name[sizeof(p->last_name) - 1] = '\0';
		cout << "�޸ĳɹ���\n";
		Sleep(1000);
	}

	void searchByDomain() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			waitAnyKey();
			return;
		}
		char targetDomain[1000];
		cout << "������Ҫ��ѯ������: ";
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
			printf("δ�ҵ�����Ϊ [%s] ���˶�Ա��\n", targetDomain);
		} else {
			printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
		}
		cout << "�����������\n";
		waitAnyKey();
	}
	void searchByName(){
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			waitAnyKey();
			return ;
		}
		char targetName[1000];
		cout << "������Ҫ��ѯ����/��: ";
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
			printf("δ�ҵ�����Ϊ [%s] ���˶�Ա��\n", targetName);
		} else {
			printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
		}
		cout << "�����������\n";
		waitAnyKey();
	}
	void searchByScore() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			waitAnyKey();
			return ;
		}
		char targetScore[1000];
		cout << "������Ҫ��ѯ�ĳɼ�: ";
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
			printf("δ�ҵ��ɼ�Ϊ [%s] ���˶�Ա��\n", targetScore);
		} else {
			printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
		}
		cout << "�����������\n";
		waitAnyKey();
	}
	void searchByDate() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			waitAnyKey();
			return ;
		}
		int targetYear, targetMonth, targetDay;
		printf("������Ҫ��ѯ����ݣ�");
		targetYear = getValidInt(1800, 2030);
		printf("������Ҫ��ѯ���·ݣ�������Ҫ������0��");
		targetMonth = getValidInt(0, 12);
		bool statusMonth = targetMonth, statusDay = 0; 
		if(statusMonth){
			printf("������Ҫ��ѯ�����ڣ�������Ҫ������0��");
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
				printf("δ�ҵ��ɼ�ȡ�����Ϊ [%d] ���˶�Ա��\n", targetYear);
			} else {
				printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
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
				printf("δ�ҵ��ɼ�ȡ������Ϊ [%d]/[%d] ���˶�Ա��\n", targetYear, targetMonth);
			} else {
				printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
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
				printf("δ�ҵ��ɼ�ȡ������Ϊ [%d]/[%d]/[%d] ���˶�Ա��\n", targetYear, targetMonth, targetDay);
			} else {
				printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
			}
		}
		cout << "�����������\n";
		waitAnyKey();
	}
	void searchByAll() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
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
		printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
		cout << "�����������\n";
		waitAnyKey();
	}
	Node* insertPublic(){
		char domainNew[1000];
		char scoreNew[1000];
		int date_yearNew; int date_monthNew; int date_dayNew;
		char first_nameNew[1000];
		char last_nameNew[1000];
		Node* node = new Node();
		printf("�������˶�Ա����");
		cin >> domainNew;
		strcpy(node->domain, domainNew);
		printf("�������˶�Ա�ɼ���");
		cin >> scoreNew;
		strcpy(node->score, scoreNew);
		printf("�������˶�Աȡ�øóɼ�������ݣ�");
		date_yearNew = getValidInt(1800, 2030);
		node->date_year = date_yearNew;
		printf("�������˶�Աȡ�øóɼ������·ݣ�");
		date_monthNew = getValidInt(1, 12);
		node->date_month = date_monthNew;
		printf("�������˶�Աȡ�øóɼ��������ڣ�");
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
		printf("�������˶�Ա�����ϣ�");
		cin >> first_nameNew;
		strcpy(node->first_name, first_nameNew);
		printf("�������˶�Ա�����֣�");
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
			cout << "�ɹ����룡\n";
			Sleep(1000); 
			return;
		}
		Node* cur = head;
		while (cur->next != NULL) cur = cur->next;
		cur->next = node;
		cout << "�ɹ����룡\n";
		Sleep(1000); 
	}
	void insertHead(){
		Node* node = insertPublic();
		if (head == NULL){
			node->next = head;
			head = node;
			cout << "�ɹ����룡\n";
			Sleep(1000); 
			return;
		}
		node->next = head;
		head = node;
		cout << "�ɹ����룡\n"; 
		Sleep(1000);
	}
	void insertMid(){
		int pos; 
		printf("��ϣ���óɼ������ڵڼ�����ź󣨵�һ������Ϊ1����"); cin >> pos;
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
			printf("λ�ò����ڣ�������"); 
			Sleep(1000); 
			return;
		}
		node->next = cur->next;
		cur->next = node;
		cout << "�ɹ����룡";
		Sleep(1000); 
	}
	void removeSingle() {
	    if (head == NULL) {
	        cout << "��ǰ���˶�Ա�ɼ���\n";
	        cout << "�����������\n";
	        waitAnyKey();
	        return;
	    }
	    printf("��ϣ��ɾ���ڼ��ųɼ���");
	    int pos = getValidInt(1, 10000000);
	
	    if (pos == 1) {
	        Node* temp = head;
	        head = head->next;
	        delete temp;
	        cout << "�ɹ�ɾ����\n";
	        Sleep(1000);
	        return;
	    }
	    Node* prev = head;
	    for (int i = 1; i < pos - 1 && prev->next != NULL; i++) {
	        prev = prev->next;
	    }
	    if (prev->next == NULL) {
	        cout << "��Ų����ڣ�\n";
	        Sleep(1000);
	        return;
	    }
	    Node* temp = prev->next;
	    prev->next = temp->next;
	    delete temp;
	    cout << "�ɹ�ɾ����\n";
	    Sleep(1000);
	}
	void removeMulti(){
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			waitAnyKey();
			return ;
		}
		while(1){
			clearScreen();
			cout << "\n=======����ɾ��=======\n";
			cout << "1. ������ɾ��\n";
			cout << "2. �����ɾ��\n";
			cout << "3. ������ɾ��\n";
			cout << "4. �������\n"; 
			cout << "0. �������˵�\n";
			int method = readMenuInt(0, 4);
			switch(method){
				case 1: removeMultiDomain(); break;
				case 2: removeMultiYear(); break;
				case 3: removeMultiName(); break;
				case 4: removeAll(); break;
				case 0: return;
				default: cout << "��������������ѡ��\n"; Sleep(1000); 
			} 
		}
	}
	void removeMultiYear() {
	    if (head == NULL) {
	        cout << "��ǰ���˶�Ա�ɼ���\n";
	        cout << "�����������\n";
	        waitAnyKey();
	        return;
	    }
	    printf("��ϣ��ɾ���ĸ���ݵĳɼ���");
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
	        cout << "δ�ҵ���Ӧ�˶�Ա�ɼ��������ԣ�\n";
	    } else {
	        printf("�ɹ�ɾ�� [%d] ���ɼ�\n", count);
	    }
	    Sleep(1000);
	}
	void removeMultiDomain(){
		if (head == NULL) {
	        cout << "��ǰ���˶�Ա�ɼ���\n";
	        cout << "�����������\n";
	        waitAnyKey();
	        return;
	    }
	    printf("��ϣ��ɾ���ĸ�����ĳɼ���");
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
	        cout << "δ�ҵ���Ӧ�˶�Ա�ɼ��������ԣ�\n";
	    } else {
	        printf("�ɹ�ɾ�� [%d] ���ɼ�\n", count);
	    }
	    Sleep(1000);
	}
	void removeMultiName(){
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			waitAnyKey();
			return ;
		}
		char targetName[1000]; int method; int count = 0; 
		printf("��ϣ��ɾ���ĸ�����ĳɼ���"); 
		scanf("%s", targetName);
		printf("����������/������(1/2)"); 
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
			cout << "δ�ҵ���Ӧ�˶�Ա�ɼ��������ԣ�\n";
			Sleep(1000);
			return ;
		}
		printf("�ɹ�ɾ�� [%d] ���ɼ�\n", count);
		Sleep(1000);
	}
	void removeAll(){
		while(head != NULL){
			Node* temp = head;
			head = head->next;
			delete temp;
		}
		cout << "�ɹ����\n";
		Sleep(1000); 
	}
	void arrangeYear(){
		cout << "��ѡ�� 1.����/2.����";
        int order = getValidInt(1, 2);
        bool asc = (order == 1);
        if (head == NULL || head->next == NULL) {
        	if(head == NULL) cout << "��ǰ���˶�Ա�ɼ���\n";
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
    	cout << "��ѡ�� 1.����/2.����";
        int order = getValidInt(1, 2);
        bool asc = (order == 1);
        if (head == NULL || head->next == NULL) {
        	if(head == NULL) cout << "��ǰ���˶�Ա�ɼ���\n";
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
    	cout << "��ѡ�� 1.����/2.����";
        int order = getValidInt(1, 2);
        bool asc = (order == 1);
        if (head == NULL || head->next == NULL) {
        	if(head == NULL) cout << "��ǰ���˶�Ա�ɼ���\n";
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
        	if(head == NULL) cout << "��ǰ���˶�Ա�ɼ���\n";
			return;
		}
		clearScreen();
		printf("���ڽ���������\n");
		arrangeName(); 
		clearScreen();
    	printf("���ڽ����������\n"); 
		arrangeYear(); 
		clearScreen();
		printf("���ڽ�����������\n");
		arrangeDomain();
		clearScreen();
		printf("���ڽ����ظ�����ɾ����\n");
        int removed = removeDuplicates();
        printf("ȥ����ɣ���ɾ�� [%d] ���ظ���¼����ǰ�� [%d] ����\n",
               removed, countNodes());
        Sleep(1500);
        clearScreen();
	}
	void printAthlete(Node* p){
		if (p == NULL) return;
		printf("������%s %s������%s���ɼ���%s��������ڣ�%d/%d/%d\n",
		p->first_name, p->last_name, p->domain, p->score, p->date_year, p->date_month, p->date_day);
	}
};
	
int main()
{
	LinkedList list;
	list.importFromFile("init_athletes_data.csv"); 
	list.init();
	return 0;
}
