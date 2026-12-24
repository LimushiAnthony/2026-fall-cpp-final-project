#include <bits\stdc++.h>
#include <windows.h>
#include <vector>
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
	void printAthlete(Node* p) {
		if (p == NULL) return;
		printf("������%s %s������%s���ɼ���%s��������ڣ�%d/%d/%d\n",
		p->last_name, p->first_name, p->domain, p->score, p->date_year, p->date_month, p->date_day);
	}
	void searchByDomain() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			int a; cin >> a; 
			return ;
		}
		char targetDomain[1000];
		cout << "������Ҫ��ѯ������: ";
		scanf("%s", targetDomain);
		Node* p = head;
		int count = 0;
		while(p != NULL){
			if (strcmp(p->domain, targetDomain) == 0){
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
		int a; cin >> a; 
	}
	void searchByName() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			int a; cin >> a; 
			return ;
		}
		char targetName[1000];
		cout << "������Ҫ��ѯ����/��: ";
		scanf("%s", targetName);
		Node* p = head;
		int count = 0;
		while(p != NULL){
			if (strcmp(p->first_name, targetName) == 0 || strcmp(p->last_name, targetName) == 0){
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
		int a; cin >> a; 
	}
	void searchByScore() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			int a; cin >> a; 
			return ;
		}
		char targetScore[1000];
		cout << "������Ҫ��ѯ�ĳɼ�: ";
		scanf("%s", targetScore);
		Node* p = head;
		int count = 0;
		while(p != NULL){
			if (strcmp(p->score, targetScore) == 0){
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
		int a; cin >> a; 
	}
	void searchByDate() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			int a; cin >> a; 
			return ;
		}
		int targetYear, targetMonth, targetDay;
		printf("������Ҫ��ѯ����ݣ�");
		targetYear = getValidInt(1800, 2030);
		printf("������Ҫ��ѯ���·ݣ�(����Ҫ������0)");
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
		int count = 0;
		if (statusMonth == 0){
			while(p != NULL){
				if (p->date_year == targetYear){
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
				if (p->date_year == targetYear && p->date_month == targetMonth){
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
				if (p->date_year == targetYear && p->date_month == targetMonth && p->date_day == targetDay){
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
		int a; cin >> a; 
	}
	void searchByAll() {
		if (head == NULL){
			cout << "��ǰ���˶�Ա�ɼ���\n";
			cout << "�����������\n";
			int a; cin >> a; 
			return ;
		}
		Node* p = head;
		int count = 0;
		while(p != NULL){
			printAthlete(p);
			count++;
			p = p->next;
		}
		printf("��ѯ��ɣ����ҵ� %d ��ƥ����˶�Ա��\n", count);
		cout << "�����������\n";
		int a; cin >> a; 
	}
	void search(){
		int method;
		while (1){
			clearScreen();
			cout << "\n=======�˶�Ա��ѯϵͳ=======\n";
			cout << "1. ���˶�Ա��Ŀ��ѯ\n"; 
			cout << "2. ���˶�Ա���Ʋ�ѯ\n"; 
			cout << "3. ���˶�Ա�ɼ���ѯ\n"; 
			cout << "4. ���˶�Ա�ɼ�ȡ�����ڲ�ѯ\n"; 
			cout << "5. ���ȫ���ɼ�\n"; 
			cout << "0. �������˵�\n";
			cin >> method; 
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
		int method;
		while(1){
			clearScreen();
			cout << "\n=======�˶�Ա�ɼ�¼��ϵͳ=======\n";
			cout << "***ע�⣬����¼�벻��ʹ�ÿո���***\n";
			cout << "1. β�˲���\n";
			cout << "2. ͷ������\n";
			cout << "3. �м����\n";
			cout << "0. �������˵�\n";
			cin >> method;
			switch(method){
				case 1: insertTail(); break;
				case 2: insertHead(); break;
				case 3: insertMid(); break;
				case 0: return;
				default: cout << "��������������ѡ��\n"; Sleep(1000); 
			} 
		}
	}
};
	
int main()
{
	LinkedList list;
	return 0;
}
