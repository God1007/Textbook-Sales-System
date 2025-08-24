#include <string>
#include <stdio.h>
#include <cstring>
#include <string>
#include <time.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <sstream>
using namespace std;
// 图书类
class Book
{
public:
	Book()
	{
	}
	Book(string isbn, string booktitle, string author, string publisher, string date, int qtyOnHand, double wholesale, double retail)
	{
		this->isbn = isbn;
		this->booktitle = booktitle;
		this->author = author;
		this->publisher = publisher;
		this->date = date;
		this->qtyOnHand = qtyOnHand;
		this->wholesale = wholesale;
		this->retail = retail;
	}
	string isbn;	  // 不同书籍唯一编号id
	string booktitle; // 书籍名称
	string author;	  // 数据作者
	string publisher; // 书籍出版人
	string date;	  // 日期yyyy-mm-dd
	int qtyOnHand;	  // 库存量
	double wholesale; // 书籍批发价
	double retail;	  // 书籍零售价
};

// 存储图书
vector<Book> bookList;
vector<Book> buyBookList;
// 从booklist.txt中将书籍信息读入到bookList中
void initFromFile()
{
	ifstream infile("booklist.txt");
	string data;
	while (!infile.eof())
	{
		Book temp;
		infile >> temp.isbn >> temp.booktitle >> temp.author >> temp.publisher >> temp.date;

		string temp4;
		infile >> temp4;
		// cout <<endl<< temp4 <<"sb"<< endl;
		temp.qtyOnHand = atoi(temp4.c_str());
		infile >> temp4;
		// cout << temp4 << endl;
		temp.wholesale = (double)atof(temp4.c_str());
		infile >> temp4;
		// cout << temp4 << endl;
		temp.retail = (double)atof(temp4.c_str());
		bookList.push_back(temp);
		// cout << temp.author<<temp.booktitle<<temp.date<<temp.isbn<<temp.qtyOnHand<<temp.retail;
	}
	/*while (infile) {
		string temp;

		infile >> temp;
		cout << temp<<endl;
	}*/
}

// 书籍信息从bookList中写入到./booklist.txt中 （文件请在项目所在文件夹下找到（右键项目---在文件夹中打开））
void outPutFromFile()
{
	ofstream ofile("booklist.txt");
	for (int i = 0; i < bookList.size(); i++)
	{
		ofile << bookList[i].isbn << "  " << bookList[i].booktitle << "  " << bookList[i].author << "  " << bookList[i].publisher << "  " << bookList[i].date << "  " << bookList[i].qtyOnHand << "  " << bookList[i].retail << "  " << bookList[i].wholesale;
		if (i != bookList.size() - 1)
		{
			ofile << endl;
		}
	}
	/*while (infile) {
		string temp;

		infile >> temp;
		cout << temp<<endl;
	}*/
}

// 主菜单函数(带输入)
int printMainMenu()
{
	cout << "教材销售系统" << endl;
	cout << "      主菜单" << endl;
	cout << "   1.结算模块" << endl;
	cout << "   2.教材管理模块" << endl;
	cout << "   3.报表模块" << endl;
	cout << "   4.退出系统" << endl
		 << endl;
	cout << "输入选择(1-4):";
	int a;
	// 输入判断
	while (scanf("%d", &a) != 1 || !(a >= 1 && a <= 4))
	{
		while (getchar() != '\n')
			; // 清空缓冲区
		cout << "请重新输入:" << endl;
	}
	return a;
}
// 收银结算界面
void printMoneyMenu()
{
	system("cls");
	// 首先把购物车里面的书籍从书库列表中移除
	for (int i = 0; i < bookList.size(); i++)
	{
		for (int j = 0; j < buyBookList.size(); j++)
		{
			if (bookList[i].booktitle == buyBookList[j].booktitle)
			{
				bookList[i].qtyOnHand -= buyBookList[j].qtyOnHand;
				if (bookList[i].qtyOnHand <= 0)
				{
					bookList.erase(bookList.begin() + i);
				}
			}
		}
	}
	// 获取当前时间
	time_t nowtime;
	// 首先创建一个time_t 类型的变量nowtime
	struct tm *p;
	// 然后创建一个新时间结构体指针 p
	time(&nowtime);
	// 使用该函数就可得到当前系统时间，使用该函数需要将传入time_t类型变量nowtime的地址值。
	p = localtime(&nowtime);
	// 由于此时变量nowtime中的系统时间值为日历时间，我们需要调用本地时间函数p=localtime（time_t* nowtime）将nowtime变量中的日历时间转化为本地时间，存入到指针为p的时间结构体中。不改的话，可以参照注意事项手动改。
	cout << "						前台销售模块\n"
		 << endl;
	printf("        日期: %d年 %d 月 %d 号\n", p->tm_year + 1900, p->tm_mon, p->tm_mday);
	double heji = 0;
	double shui = 0;
	cout << "    数量	    ISBN号			书名		单价		金额" << endl;
	for (int i = 0; i < buyBookList.size(); i++)
	{
		cout << "    " << buyBookList[i].qtyOnHand << "     " << buyBookList[i].isbn << "      " << buyBookList[i].booktitle << "       " << buyBookList[i].retail << "        " << buyBookList[i].retail * buyBookList[i].qtyOnHand << endl
			 << endl;
		;
		;
		heji += buyBookList[i].retail;
	}
	cout << "------------------------------------------------------------------------------------------------------" << endl;
	cout << "销售合计: " << heji << endl;
	shui = heji * 0.06;
	cout << "零售税：  " << shui << endl;
	cout << "应付金额: " << heji + shui << endl;
	outPutFromFile();
}
// 查找某本书的信息
void findBook()
{
	cout << "请输入你要查找的书籍的id：";
	string id;
	cin >> id;
	for (int i = 0; i < bookList.size(); i++)
	{
		if (bookList[i].isbn == id)
		{
			cout << "库存	    ISBN号	   书名	   单价	   作者     出版人" << endl;
			cout << bookList[i].qtyOnHand << "    " << bookList[i].isbn << "    " << bookList[i].booktitle << "    " << bookList[i].retail << "    " << bookList[i].author << "    " << bookList[i].publisher;
			break;
		}
	}
}
// 收银台菜单
int buyBookMenu()
{
	cout << "张世宇图书管理系统" << endl;
	cout << "    收支选购台" << endl;
	cout << "   1.买书" << endl;
	cout << "   2.结算" << endl;
	cout << "   3.返回上一级" << endl;
	cout << "输入选择(1-3):";
	int a;
	// 输入判断
	while (scanf("%d", &a) != 1 || !(a >= 1 && a <= 3))
	{
		while (getchar() != '\n')
			; // 清空缓冲区
		cout << "请重新输入:" << endl;
	}
	return a;
}
// 根据书名和数量将书籍放入购物车
bool addBookToCar(string name, int num)
{
	for (int i = 0; i < bookList.size(); i++)
	{
		if (bookList[i].booktitle == name)
		{
			if (num > bookList[i].qtyOnHand)
			{
				return false;
			}
			Book temp;
			temp.author = bookList[i].author;
			temp.date = bookList[i].date;
			temp.qtyOnHand = num;
			temp.booktitle = name;
			temp.publisher = bookList[i].publisher;
			temp.isbn = bookList[i].isbn;
			temp.retail = bookList[i].retail;
			temp.wholesale = bookList[i].wholesale;
			buyBookList.push_back(temp);
			return true;
		}
	}
	return false;
}
void addBook()
{
	cout << "请输入你要增加的书籍（按照：(注：如果书名一样则只有数量生效)）(id 书名 零售价 批发价 出版日期 作者 出版人 数量)" << endl;
	Book b;
	int count, flag = 0;
	cin >> b.isbn >> b.booktitle >> b.retail >> b.wholesale >> b.date >> b.author >> b.publisher >> count;
	for (int i = 0; i < bookList.size(); i++)
	{
		if (bookList[i].booktitle == b.booktitle)
		{
			bookList[i].qtyOnHand += count;
			break;
			flag = 1;
		}
	}
	// 如果没有同名书籍 则是新书
	if (flag == 0)
	{
		b.qtyOnHand = count;
		bookList.push_back(b);
	}
	outPutFromFile();
}

void deleteBook()
{
	cout << "请输入你要删除书的书名:";
	string name;
	cin >> name;
	for (int i = 0; i < bookList.size(); i++)
	{
		if (bookList[i].booktitle == name)
		{
			bookList.erase(bookList.begin() + i);
			outPutFromFile();
			return;
		}
	}
	cout << "此书籍不存在\n";
}

void updateBook()
{
	cout << "请输入你要修改书的书名：";
	string name;
	cin >> name;
	for (int i = 0; i < bookList.size(); i++)
	{
		if (bookList[i].booktitle == name)
		{
			cout << "请输入书的新标题:";
			Book b;
			b.isbn = bookList[i].isbn;
			cin >> b.booktitle;
			cout << "请输入书的发行日期:";
			cin >> b.date;
			cout << "请输入书的作者:";
			cin >> b.author;
			cout << "请输入书的出版者:";
			cin >> b.publisher;
			cout << "请输入书的零售价:";
			cin >> b.retail;
			cout << "请输入书的批发价:";
			cin >> b.wholesale;
			bookList[i] = b;
			outPutFromFile();
		}
	}
}
// 书库操作菜单函数(带输入)
int printBookManageMenu()
{
	cout << "张--图书管理系统" << endl;
	cout << "    书库管理模块" << endl;
	cout << "   1.查找某本书的信息" << endl;
	cout << "   2.增加书" << endl;
	cout << "   3.修改书的信息" << endl;
	cout << "   4.删除书" << endl;
	cout << "   5.返回到主菜单" << endl;
	cout << "输入选择(1-5):";
	int a;
	// 输入判断
	while (scanf("%d", &a) != 1 || !(a >= 1 && a <= 5))
	{
		while (getchar() != '\n')
			; // 清空缓冲区
		cout << "请重新输入:" << endl;
	}
	return a;
}

// 返回选择 显示书库列表
int bookListPrint()
{
	cout << "        图书管理系统" << endl;
	cout << "           报表模块" << endl;
	cout << "     1.全部书籍列表" << endl;
	cout << "     2.按零售价列表" << endl;
	cout << "     3.按批发价列表" << endl;
	cout << "     4.按库存列表" << endl;
	cout << "     5.按书价值额列表" << endl;
	cout << "     6.按进书日期列表" << endl;
	cout << "     7.返回上一级" << endl;
	cout << "输入选择(1-7):";
	int a;
	// 输入判断
	while (scanf("%d", &a) != 1 || !(a >= 1 && a <= 7))
	{
		while (getchar() != '\n')
			; // 清空缓冲区
		cout << "请重新输入:" << endl;
	}
	return a;
}
bool retailComp(const Book &a, const Book &b)
{
	return a.retail > b.retail;
}
bool wholesaleComp(const Book &a, const Book &b)
{
	return a.wholesale > b.wholesale;
}
bool kucunComp(const Book &a, const Book &b)
{
	return a.qtyOnHand > b.qtyOnHand;
}

bool jiazhiComp(const Book &a, const Book &b)
{
	return a.qtyOnHand * a.wholesale > b.qtyOnHand * b.wholesale;
}
bool dateComp(const Book &a, const Book &b)
{
	return a.date > b.date;
}
// 1.直接列表
// 2.零售价
// 3.批发价
// 4.库存
// 5.价值
// 6.日期
// 7.上一级
void sortedBookListByChoice(int choice)
{
	if (choice == 1)
	{
	}
	else if (choice == 2)
	{
		sort(bookList.begin(), bookList.end(), retailComp);
	}
	else if (choice == 3)
	{
		sort(bookList.begin(), bookList.end(), wholesaleComp);
	}
	else if (choice == 4)
	{
		sort(bookList.begin(), bookList.end(), kucunComp);
	}
	else if (choice == 5)
	{
		sort(bookList.begin(), bookList.end(), jiazhiComp);
	}
	else if (choice == 6)
	{
		sort(bookList.begin(), bookList.end(), dateComp);
	}
}
// 打印全部书籍
void printBookList()
{
	cout << "       图书管理系统" << endl;
	cout << "         书的资料" << endl;
	for (int i = 0; i < bookList.size(); i++)
	{
		cout << "--------------------------" << endl;
		cout << " ISBN号：" << bookList[i].isbn << endl;
		cout << " 书  名：" << bookList[i].booktitle << endl;
		cout << " 作  者：" << bookList[i].author << endl;
		cout << " 出版社：" << bookList[i].publisher << endl;
		cout << "进书日期：" << bookList[i].date << endl;
		cout << " 库存数：" << bookList[i].qtyOnHand << endl;
		cout << " 批发价：" << bookList[i].wholesale << endl;
		cout << " 零售价：" << bookList[i].retail << endl;
		cout << "--------------------------" << endl;
	}
}

void buybook()
{

	printBookList();

	cout << "请输入你要加入购物车的书籍的名称：";
	string title;
	cin >> title;
	cout << "请输入你要加入购物车的书籍的数量: ";
	int num;
	cin >> num;
	if (!addBookToCar(title, num))
	{
		cout << "库存不足！！！！";
		system("pause");
	}
}
int main()
{
	initFromFile();
	while (1)
	{
		system("cls");
		int choice = printMainMenu();
		if (choice == 4)
			break;
		switch (choice)
		{
		case 1:
		{
			while (1)
			{
				system("cls");
				int choice = buyBookMenu();
				system("cls");
				if (choice == 3)
					break;
				if (choice == 1)
				{
					buybook();
				}
				else if (choice == 2)
				{
					printMoneyMenu();
					system("pause");
				}
			}
			break;
		}
		case 2:
		{
			system("cls");
			int contiflag = 1;
			while (contiflag)
			{
				int choice2 = printBookManageMenu();
				system("cls");

				switch (choice2)
				{
				case 1:
				{
					findBook();
					system("pause");
					break;
				}
				case 2:
				{
					addBook();
					cout << "添加成功" << endl;
					system("pause");
					break;
				}
				case 3:
				{
					updateBook();
					cout << "修改成功" << endl;
					system("pause");
					break;
				}
				case 4:
				{
					deleteBook();
					system("pause");
					break;
				}
				case 5:
				{
					contiflag = 0;
					break;
				}
				default:
					break;
				}
				break;
			}
			break;
		}
		case 3:
		{
			int choice5 = 1;
			while (choice5 != 7)
			{
				system("cls");
				choice5 = bookListPrint();
				if (choice5 == 7)
					break;
				system("cls");
				sortedBookListByChoice(choice5);
				printBookList();
				system("pause");
			}
			break;
		}
		case 4:
		{
			return 0;
		}
		default:
			break;
		}
	}
}
