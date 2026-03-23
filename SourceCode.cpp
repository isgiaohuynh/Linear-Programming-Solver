/*
				 PROJECT: GIẢI BÀI TOÁN QUY HOẠCH TUYẾN TÍNH
				 TÁC GIẢ: CHIÊM HUỲNH GIAO & NGUYỄN HỌC BẢO HÂN
*/
#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>
#include <conio.h>
#include <cstdio>
using namespace std;

void inputValues(double a[][100], int& num_param, int& constraints, int& m, int& n, int& z, int var_constr[]);
void insertNegacol(double a[][100], int m, int& n, int k);
void deleteCol(double a[][100], int m, int& n, int k);
void convertMatrix(double a[][100], double b[][100], int& m, int& n, int& newRow, int& newCol);
int inputParam(double a[][100], int n);
int outputParam(double a[][100], int m, int k, int baseParam[]);
void SimplexMethod(double b[][100], int p, int q, int num_param, int constraints, int z, int print, int var_constr[]);
void BlandMethod(double b[][100], int p, int q, int num_param, int constraints, int z, int print, int var_constr[]);
int inputBlandParam(double a[][100], int n);
int countZero(double a[][100], int n);
void outputResult(double a[][100], int m, int n, int num_param, int constraints, double res[], int z, int baseindex[], int var_constr[]);
void convertMatrix2(double a[][100], double b[][100], int& m, int& n, int& newRow, int& newCol);
void two_PhaseMethod(double a[][100], int m, int n, int num_param, int constraints, int z, int print, int var_constr[]);
int findSuitMethod(double a[][100], int m, int n);

void SET_COLOR(int color)
{
	WORD wColor;


	HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	if (GetConsoleScreenBufferInfo(hStdOut, &csbi))
	{
		wColor = (csbi.wAttributes & 0xF0) + (color & 0x0F);
		SetConsoleTextAttribute(hStdOut, wColor);
	}
}


int main()
{
	system("color 7");
	SET_COLOR(4);
	cout << "\t== CHUONG TRINH GIAI BAI TOAN QUY HOACH TUYEN TINH! ==\t" << endl;
	int luachon;
	while (1) {
		cout << "\t\t\t\t==============" << endl;
		cout << "\t\t\t\t     MENU     " << endl;
		cout << "\t\t\t\t==============" << endl;
		cout << " " << endl;
		SET_COLOR(2);
		cout << "\t\t\t1. Giai bai toan" << endl;
		SET_COLOR(3);
		cout << "\t\t\t2. Thoat (nhan bat ky nut nao)" << endl;
		SET_COLOR(4);
		cout << "Hay nhap lua chon cua ban: ";
		cin >> luachon;
		switch (luachon) {
		case 1: {
			system("cls");
			Sleep(1000);
			SET_COLOR(2);
			cout << "NHAP BAI TOAN" << endl;
			int var_constr[10];
			double a[100][100];
			double b[100][100];
			int m, n, z, var;
			int p, q;
			int params, cons;
			inputValues(a, params, cons, m, n, z, var_constr);
			int method = findSuitMethod(a, m, n);
			int print;
			cout << "Ban co muon in ra man hinh cac tu vung sau moi vong lap khong: ";
			cout << "Co : 1\nKhong: any num\n";
			cin >> print;
			if (method == 1)
			{
				cout << "Giai bai toan bang phuong phap Don Hinh\n";
				SimplexMethod(a, m, n, params, cons, z, print, var_constr);
			}
			else if (method == 2)
			{
				cout << "Giai bai toan bang phuong phap xoay Bland\n";
				BlandMethod(a, m, n, params, cons, z, print, var_constr);
			}
			else
			{
				cout << "Giai bai toan bang phuong phap 2 pha\n";
				two_PhaseMethod(a, m, n, params, cons, z, print, var_constr);
			}
			cout << "\n\nNhan mot phim bat ky de quay lai man hinh chinh: ";
			cin.ignore();
			getchar();
			//break;
			system("cls");
			Sleep(1000);
			continue;
		}
		default:
			system("cls");
			break;
		}
		system("cls");
		SET_COLOR(3);
		cout << "Cam on ban da su dung chuong trinh cua chung toi!";
		break;
	}
	return 0;
}


// Hàm có chức năng tiếp nhận bài toán đầu vào dưới 1 dạng bất kỳ và chuyển thành bài dạng chuẩn tắc
void inputValues(double a[][100], int& num_param, int& constraints, int& m, int& n, int& z, int var_constr[])
{
	cout << "Nhap so luong bien: ";
	cin >> num_param;
	cout << "Nhap so luong rang buoc: ";
	cin >> constraints;
	m = constraints + 1;  // khai báo số dòng ma trận bằng với số lượng ràng buộc + hàm mục tiêu
	n = num_param + 2;
	z;
	cout << "Chon mien gia tri can tim cho ham muc tieu\n";
	cout << "1. MIN\n";
	cout << "2. MAX\n" << " ";
	cin >> z;

	for (int i = 0; i < m; i++)
	{
		if (i == 0)
		{
			cout << "Nhap ham muc tieu z:\n";
			for (int j = 0; j < num_param; j++)
			{
				cout << "He so cua x" << j + 1 << ": ";
				cin >> a[i][j];
			}
			if (z == 2)  // chuyển max 
			{
				for (int j = 0; j < num_param; j++)
				{
					a[i][j] = -a[i][j];
				}
				z = -1; // lấy giá trị âm 
			}
			a[0][n - 1] = 0;
			a[0][n - 2] = 0;

		}
		else
		{
			int equal_exp = 0;  // lưu số lượng biểu thức chứa dấu bằng
			if (i == 1)
				cout << "< Nhap cac rang buoc bieu thuc >\n";
			cout << "Rang buoc [" << i - equal_exp << "]:\n";
			for (int j = 0; j < n; j++)
			{
				if (j == n - 2)
				{
					do
					{
						cout << "+ 0. (=) \n ";
						cout << "+ 1. (>=) \n";
						cout << "+ 2. (<=)\n";
						cout << " Chon dau:";
						cin >> a[i][j];
					} while (a[i][j] > 2 || a[i][j] < 0);
				}
				else if (j == n - 1)
				{
					cout << "Nhap b:";
					cin >> a[i][j];
					if (i != 0)
					{
						// in ra màn hình các ràng buộc sau khi ng dùng nhập
						cout << "[" << i << "]: ";
						for (int k = 0; k < n; k++)
						{
							if (k == n - 2)
							{
								if (a[i][k] == 0)
									cout << " = ";
								else if (a[i][k] == 1)
									cout << " >= ";
								else
									cout << " <= ";
							}
							else if (k == n - 1)
							{
								cout << a[i][k] << "\n";
							}
							else
							{
								if (k != 0 && a[i][k] > 0)
								{
									if (a[i][k] == 0)
									{
										cout << "";
									}
									else
									{
										if (a[i][k] == 1)
											cout << " + " << "x" << k + 1 << " ";
										else if (a[i][k] == -1)
											cout << " - " << "x" << k + 1 << " ";
										else
										{
											cout << " + " << a[i][k] << "x" << k + 1 << " ";
										}
									}
								}
								else
								{
									if (a[i][k] == 0)
									{
										cout << "";
									}
									else
									{
										if (a[i][k] == 1)
											cout << "x" << k + 1 << " ";
										else if (a[i][k] == -1)
											cout << " - " << "x" << k + 1 << " ";
										else
											cout << a[i][k] << "x" << k + 1 << " ";
									}

								}
							}
						}
					}
					// Biếu thức ràng buộc chứa dấu '='
					if (a[i][n - 2] == 0)
					{
						constraints++; // tăng số lượng ràng buộc lên
						equal_exp++; // tăng biến đếm
						for (int t = 0; t < n; t++)  // tạo thêm ngay sau đó 1 dòng chứa giá trị đối của dòng i
						{
							a[i + 1][t] = -a[i][t];
						}
						m++; // tăng số dòng ma trận
						i++;
					}
					// Trường hợp dấu của RB là '>='
					else if (a[i][n - 2] == 1)
					{
						for (int t = 0; t < n; t++)
						{
							a[i][t] = -a[i][t];  // đổi dấu các biến để đưa về TH (<=) đúng như dạng chuẩn
						}
					}
				}
				else
				{
					cout << "He so cua x" << j + 1 << ": ";
					cin >> a[i][j];
					if (i == 0 && z == 2)
					{
						a[i][j] = -a[i][j];
					}

				}
			}

		}

	}
	if (z == 2)
		z = -1;
	deleteCol(a, m, n, n - 2); // xóa cột dấu sau khi đã chuyển hết về dạng chuẩn tắc

	cout << "Nhap dieu kien bien:\n";
	int f_Val = 0;
	for (int i = 0; i < num_param; i++)
	{
		cout << "+ 0. tu do\n ";
		cout << "+ 1. >= 0\n";
		cout << "+ 2. <= 0\n";
		cout << "x" << i + 1 - f_Val << ":";
		cin >> var_constr[i];
		if (var_constr[i] == 2) // nếu xi <=0
		{
			insertNegacol(a, m, n, i + 1); // đối dấu cột chứa biến đó
			deleteCol(a, m, n, i); // xóa cột cũ
		}
		if (var_constr[i] == 0) // biến tự do
		{
			f_Val++;
			insertNegacol(a, m, n, i + 1);  // thêm cột có dấu dối với cột cũ 
			num_param++; // tăng số lượng biến
			i++;
		}
	}
}
// hàm thêm vào ma trận cột cạnh cột k có các giá trị trái dấu với k
void insertNegacol(double a[][100], int m, int& n, int k)
{
	for (int i = 0; i < m; i++)
	{
		for (int j = n; j > k; j--)
		{
			a[i][j] = a[i][j - 1];
		}
		a[i][k] = -a[i][k - 1];
	}
	n++;
}
// xóa cột thứ k trong ma trận m dòng n cột
void deleteCol(double a[][100], int m, int& n, int k)
{
	for (int i = 0; i < m; i++)
	{
		for (int j = k; j < n; j++)
		{
			a[i][j] = a[i][j + 1];
		}
	}
	n--;
}
// Xuất các bước lặp ra màn hình
void outputLoop(double a[][100], int m, int n, int params, int cons, int baseparam[100])
{
	cout << fixed << setprecision(2);
	for (int i = 0; i < m; i++)
	{
		if (i == 0)
		{
			cout << "z =" << "   ";
		}
		else
		{
			if (baseparam[i - 1] > params)
			{
				cout << "w" << baseparam[i - 1] - params << "=   ";
			}
			else
				cout << "x" << baseparam[i - 1] << "=   ";
		}
		for (int j = 0; j < n; j++)
		{
			if (j == 0)
			{
				if (a[i][j] == 0)
					cout << "       ";
				else if (a[i][j] > 0)
					cout << " " << a[i][j] << "    ";
				else cout << a[i][j] << "    ";
			}
			else
			{
				if (j == baseparam[i - 1])
				{
					cout << "       ";
				}
				else
				{
					if (j > params)
					{
						if (a[i][j] == 0)
							cout << "       ";
						else if (a[i][j] > 0)
						{
							cout << "+" << a[i][j] << "w" << j - params << "   ";
						}
						else
							cout << a[i][j] << "w" << j - params << "   ";

					}
					else
					{
						if (a[i][j] == 0)
							cout << "       ";
						else if (a[i][j] > 0)
						{
							cout << "+" << a[i][j] << "x" << j << "   ";
						}
						else
							cout << a[i][j] << "x" << j << "   ";
					}

				}
			}
		}
		if (i == 0)
		{
			cout << "\n----------------------------------------------------------------------------\n";
		}
		cout << endl;
	}

}
// Xuất các bước lặp trong pha 1 bài toán 2 pha (có x0)
void outputLoop_(double a[][100], int m, int n, int params, int cons, int baseparam[100])
{
	cout << fixed << setprecision(2);
	for (int i = 0; i < m; i++)
	{
		if (i == 0)
		{
			cout << "S =" << "   ";
		}
		else
		{
			if (baseparam[i - 1] > params)
			{
				cout << "w" << baseparam[i - 1] - params << "=   ";
			}
			else
				cout << "x" << baseparam[i - 1] << "=   ";
		}
		for (int j = 0; j < n; j++)
		{
			if (j == 0)
			{
				if (a[i][j] == 0)
					cout << "       ";
				else if (a[i][j] > 0)
					cout << " " << a[i][j] << "    ";
				else cout << a[i][j] << "    ";
			}
			else
			{
				if (j == baseparam[i - 1] + 1)
				{
					cout << "       ";
				}
				else
				{
					if (j > params + 1)
					{
						if (abs(a[i][j]) == 0)
							cout << "       ";
						else if (a[i][j] > 0)
						{
							cout << "+" << a[i][j] << "w" << j - params - 1 << "   ";
						}
						else
							cout << a[i][j] << "w" << j - params - 1 << "   ";

					}
					else
					{
						if (abs(a[i][j]) == 0)
							cout << "       ";
						else if (a[i][j] > 0)
						{
							cout << "+" << a[i][j] << "x" << j - 1 << "   ";
						}
						else
							cout << a[i][j] << "x" << j - 1 << "   ";
					}

				}
			}
		}
		if (i == 0)
		{
			cout << "\n----------------------------------------------------------------------------\n";
		}
		cout << endl;
	}

}
// Tạo ma trận phù hợp sử dụng cho 2 phương pháp đơn hình và Bland
void convertMatrix(double a[][100], double b[][100], int& m, int& n, int& newRow, int& newCol)
{
	for (int i = 0; i < m; i++)
	{
		double tempt = a[i][n - 1]; //tạo ma trận chứa cột cuối, là chỉ số b
		for (int j = n - 1; j > 0; j--) //bắt đầu dời cột này từ cuối lên đầu cho giống với format của bài toán
		{
			a[i][j] = a[i][j - 1];
		}
		a[i][0] = tempt;
	}
	newRow = m;
	newCol = n + (m - 1); //số cột mới bằng số cột ban đầu cộng cho số dòng cũ trừ đi 1 (trừ đi hàm mục tiêu, chỉ tính các ràng buộc)
	//tạo 1 ma trận rỗng chứa toàn giá trị 0, với số cột mới và số dòng mới
	for (int i = 0; i < newRow; i++) {
		for (int j = 0; j < newCol; j++) {
			b[i][j] = 0;
		}
	}

	//sao chép những giá trị của ma trận cũ vào mảng này
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++)
		{
			if (i != 0 && j != 0) //nếu không phải những giá trị trên dòng 0, tức hàm mục tiêu, hoặc ở cột b, thì ta tiến hành đổi dấu
			{
				b[i][j] = -a[i][j];
			}
			else
				b[i][j] = a[i][j];

		}
	}
	//xét từng dòng và tạo ma trận đơn vị bên trong ma trận mới, kế bên ma trận cũ
	for (int i = 1; i < m; i++) {
		b[i][n + i - 1] = -1;
	}
}
//Tạo ma trận sử dụng cho bài toán 2 pha
void convertMatrix2(double a[][100], double b[][100], int& m, int& n, int& newRow, int& newCol)
{
	for (int i = 0; i < m; i++)
	{
		double tempt = a[i][n - 1];
		for (int j = n - 1; j > 0; j--)
		{
			a[i][j] = a[i][j - 1];
		}
		a[i][0] = tempt;
	}
	newRow = m;
	newCol = n + m; //số cột mới bằng số cột ban đầu cộng cho số dòng cũ trừ đi 1 (trừ đi hàm mục tiêu, chỉ tính các ràng buộc)
	//tạo 1 ma trận rỗng chứa toàn giá trị 0, với số cột mới và số dòng mới
	for (int i = 0; i < newRow; i++) {
		for (int j = 0; j < newCol; j++) {
			if (j == 1) //nếu là cột 1, ta tạo 1 cột chứa toàn giá trị 1, tức x0 (bài toán bổ trợ)
			{
				b[i][j] = 1;
			}
			else
			{
				b[i][j] = 0; //không phải thì tạo ma trận rỗng
			}
		}
	}

	//sao chép những giá trị của ma trận cũ vào mảng này

	for (int i = 1; i < m; i++) {
		for (int j = 0; j < n; j++)
		{
			if (i != 0 && j != 0)
				b[i][j + 1] = -a[i][j];
			else
				b[i][j] = a[i][j];

		}
	}
	//xét từng dòng và tạo ma trận đơn vị bên trong ma trận mới, kế bên ma trận cũ
	for (int i = 1; i < m; i++) {
		b[i][n + i] = -1;
	}
}
// Hàm trả về cột chứa biến vào (âm nhất)
int inputParam(double a[][100], int n)
{
	int p = -1; //khởi tạo giá trị 
	for (int i = 1; i < n; i++)
	{
		if (a[0][i] < 0) //nếu trong hàng chứa hàm mục tiêu có xuất hiện giá trị âm
		{

			if (p != -1) //khi đã tìm thấy giá trị âm nhất và gán cho p 
			{
				if (a[0][i] < a[0][p]) //bắt đầu so sánh xem có giá trị nào khác nhỏ hơn giá trị âm mới tìm được hay không
					p = i; //nếu có thì tiếp tục gán index của vị trí này cho p
			}
			else
				p = i;
		}
	}
	return p; //trả về index chứa giá trị âm nhất trong hàm mục tiêu
}
// Tìm biến ra cho từ vựng mới trong matrix m dòng với chỉ số biến vào k tương ứng
int outputParam(double a[][100], int m, int k, int baseParam[])
{
	int o = -1; //khởi tạo giá trị, chuẩn bị tìm index 
	for (int i = 1; i < m; i++) //duyệt qua các biến cơ sở, trừ cột chứa giá trị b
	{
		if (a[i][k] < 0) //k là index chứa vị trí có giá trị âm nhất trong hàm mục tiêu, và nếu ta tìm được index nào chứa giá trị aij âm thì tiếp tục so sánh tỷ số bi/aij
		{
			if (o != -1)
			{
				if (abs(a[i][0] / a[i][k]) < abs(a[o][0] / a[o][k])) //nếu tỷ số bi/aij của 1 biến cơ sở nhỏ hơn so với tỷ số đã được gán
					o = i; //thì lại tiếp tục gán cho nó 
				else if (abs(a[i][0] / a[i][k]) == abs(a[o][0] / a[o][k])) //nếu như xuất hiện hai tỷ số nhỏ nhất
				{
					if (baseParam[i - 1] < baseParam[o - 1]) //thì ta ưu tiên biến ra nằm trên biến cơ sở có chỉ số nhỏ nhất
					{
						o = i;
					}
				}
			}
			else
				o = i;
		}
	}
	return o;
}
// đếm số lượng biến có giá trị 0 trong matrix
int countZero(double a[][100], int n)
{
	int cnt = 0;
	for (int i = 1; i < n; i++)
	{
		if (a[0][i] == 0)
		{
			cnt++;
		}
	}
	return cnt;
}
// Hàm xuất ra màn hình các ràng buộc về biểu thức và dấu của bài toán vô số nghiệm
void OutPutInfiniteSolution(double a[][100], int m, int n, int num_param, int constraints, double res[], int z, int baseindex[], int var_constr[]) // Xuất ra các điều kiện khi BT vô số nghiệm
{
	for (int i = 1; i < n; i++)
	{
		if (a[0][i] != 0)
		{
			int cnt = 0;
			for (int j = 0; j < n - 1; j++)
			{
				if (baseindex[j] == i)
				{
					cnt++;
					break;
				}
			}
			if (cnt == 0)
			{
				for (int k = 0; k < m; k++)
				{
					a[k][i] = 0;
					var_constr[i] = 3; // lưu lại điều kiện biến -> 3 <=> '='
				}
			}
		}
	}
	for (int i = 0; i < num_param; i++)
	{
		cout << "x" << i + 1;
		switch (var_constr[i])
		{
		case 1:   cout << " >= " << 0 << ", ";
		case 2:   cout << " <= " << 0 << ", ";
		case 3:   cout << " <= " << 0 << ", ";
		default:
			cout << " thuoc R " << ", ";
		}
		if (i == num_param - 1)
			cout << "thoa: \n";
	}
	cout << fixed << setprecision(2);
	for (int i = 1; i < m; i++)
	{
		if (baseindex[i - 1] > num_param)
		{
			cout << "w" << baseindex[i - 1] - num_param << "=   ";
		}
		else
			cout << "x" << baseindex[i - 1] << "=   ";
		for (int j = 0; j < n; j++)
		{
			if (j == 0)
			{
				cout << a[i][j] << "    ";
			}
			else
			{
				if (j == baseindex[i - 1])
				{
					cout << "        ";
				}
				else
				{
					if (j > num_param)
					{
						if (a[i][j] > 0)
						{
							if (a[i][j] == 1)
								cout << "+" << "w" << j - num_param << "      ";
							else
								cout << "+" << a[i][j] << "w" << j - num_param << "   ";
						}
						else if (a[i][j] == 0)
							cout << "      ";
						else if (a[i][j] == -1)
							cout << "-" << "w" << j - num_param << "       ";
						else
							cout << a[i][j] << "w" << j - num_param << "   ";

					}
					else
					{
						if (a[i][j] > 0)
						{
							if (a[i][j] == 1)
								cout << "+" << "x" << j << "      ";
							else
								cout << "+" << a[i][j] << "x" << j << "   ";
						}
						else if (a[i][j] == 0)
							cout << "      ";
						else if (a[i][j] == -1)
							cout << "-" << "x" << j << "     ";
						else
							cout << a[i][j] << "x" << j << "   ";
					}

				}
			}
			cout << " >= 0 \n";

		}

	}
}
// hàm lưu lại giá trị các biến từ ma trận và xuất kết quả ra màn hình
void outputResult(double a[][100], int m, int n, int num_param, int constraints, double res[], int z, int baseindex[], int var_constr[])
{

	if (countZero(a, n) < constraints) // số lượng biến bằng 0 không ở hàm mục tiêu ít hơn số lượng biến cơ sở
	{
		cout << "Bai toan vo so nghiem";
		OutPutInfiniteSolution(a, m, n, num_param, constraints, res, z, baseindex, var_constr);
		return;
	}
	res[0] = a[0][0] * z; // Nếu là Max=> z=-1 ta lấy giá trị đối của z ở từ vựng tối ưu
	for (int i = 0; i < constraints; i++)
	{
		res[baseindex[i]] = a[i + 1][0];   // lưu lại giá trị nghiệm của các biến ở vị trí cơ sở
	}
	cout << "\n" << "Nghiem cua bai toan la: \n";
	int f_Var = 0;  // đếm số lượng biến tự do 
	// Xuất các nghiệm ra màn hình
	for (int i = 1; i <= num_param; i++)
	{
		if (var_constr[i - 1] == 0)  // là biến tự do
		{
			cout << "x" << i - f_Var << " = " << res[i] - res[i + 1] << "\n";  // xi=(Xi+)-(Xi-)
			f_Var++;
			i++;  // không lưu giá trị của biến tiếp theo nữa (Xi-)
		}
		else if (var_constr[i - 1] == 2)  // Xi<0 => Xi=-Xi
			cout << "x" << i - f_Var << " = " << res[i] * (-1) << "\n";
		else
			cout << "x" << i - f_Var << " = " << res[i] << "\n";
	}
	cout << "Gia tri toi uu z= " << res[0];  // xuất giá trị tối ưu ra màn hình

}
// hàm xác địng biến vào trong pp Bland
int inputBlandParam(double a[][100], int n)
{
	int p = -1;
	for (int i = 1; i < n; i++)  // tìm vị trí của biến âm đầu tiên
	{
		if (a[0][i] < 0)
		{
			p = i;
			return p;
		}
	}
	return p;
}
// hàm tìm pp giải phù hợp với bài toán đầu vào
int findSuitMethod(double a[][100], int m, int n)
{
	int b = 0; // lưu số biến có giá trị 0
	int t = 0; // lưu số biến có giá trị âm
	for (int i = 1; i < m; i++)
	{
		if (a[i][n - 1] == 0) // bi =0
		{
			b++;
		}
		else if (a[i][n - 1] < 0) //  bi<0
		{
			t++;
		}
	}
	if (t > 0) // tồn tại bi<0
		return 3;
	else if (b > 0) // tồn tại b=0
		return 2;
	return 1;
}
// PHƯƠNG PHÁP ĐƠN HÌNH
void SimplexMethod(double b[][100], int p, int q, int num_param, int constraints, int z, int print, int var_constr[])
{
	double a[100][100];
	int m, n;
	// convert Matrix
	convertMatrix(b, a, p, q, m, n);
	// khởi tạo mảng lưu các index của biến cơ sở
	int baseparam_index[10];
	for (int i = 0; i < m - 1; i++)
	{
		baseparam_index[i] = q + i;
	}
	cout << "\nTu vung ban dau\n";
	outputLoop(a, m, n, num_param, constraints, baseparam_index);
	cout << "\n";
	int loop = 0;
	while (1)
	{
		// khởi tạo biến vào, biến ra
		int in = inputParam(a, n);
		int out;
		if (in != -1) // nếu có biến vào, tiếp tục tìm biến ra
		{
			out = outputParam(a, m, in, baseparam_index);
			if (out == -1) // có vào không ra => VN
			{
				cout << "Co bien vao, khong co bien ra => Bai toan khong gioi noi!";
				if (z == 1)
				{
					cout << "min z = -inf";
				}
				else
					cout << "max z = +inf";
				break;
			}
		}
		else // không có biến vào => từ vựng tối ưu, dừng thuật toán
		{
			break;
		}
		baseparam_index[out - 1] = in;
		for (int i = 0; i < m; i++)
		{
			if (i != out)
			{
				double k = a[i][in] / a[out][in]; //tỷ số giữa hệ số cột chứa biến vào của dòng đang xét và dòng có biến ra
				for (int j = 0; j < n; j++) // duyệt dòng
				{
					a[i][j] = a[i][j] - k * a[out][j];
				}
			}
		}
		double k = a[out][in] / -1; // đưa hệ số của biến .... về -1
		for (int j = 0; j < n; j++)
		{
			a[out][j] /= k;    // chia các cột trên dòng chứa biến vào cho hệ số của biến được chọn để xoay
		}
		loop++;
		// nếu được người dùng yêu cầu => in các từ vựng ra màn hình
		if (print == 1)
		{
			cout << "\nVong lap thu " << loop << " : \n";
			outputLoop(a, m, n, num_param, constraints, baseparam_index);
		}
	}
	double res[100] = {};
	if (print != 1)   // in ra số bước lặp cuối cùng
		cout << "\n So buoc lap: " << loop << "\n";
	outputResult(a, m, n, num_param, constraints, res, z, baseparam_index, var_constr);
}
// Giải BT bằng pp xoay Bland
void BlandMethod(double b[][100], int p, int q, int num_param, int constraints, int z, int print, int var_constr[])
{
	double a[100][100];
	int m, n;
	// chuyển thành ma trận đúng dạng có thể tính toán
	convertMatrix(b, a, p, q, m, n);
	// khởi tạo mảng lưu các index của biến cơ sở
	int baseparam_index[10];
	for (int i = 0; i < m - 1; i++)
	{
		baseparam_index[i] = q + i;
	}
	cout << "\nTu vung ban dau:\n";
	outputLoop(a, m, n, num_param, constraints, baseparam_index);
	int loop = 0;
	// Tìm từ vựng tối ưu
	while (1)
	{
		// khởi tạo biến vào, biến ra
		int in = inputBlandParam(a, n);
		int out;
		if (in != -1) // nếu có biến vào, tiếp tục tìm biến ra
		{
			out = outputParam(a, m, in, baseparam_index);
			if (out == -1) // có vào không ra => VN
			{
				cout << "Khong co bien ra\n";
				cout << "Bai toan vo nghiem!";
				break;
			}
		}
		else // không có biến vào
		{
			break;
		}
		baseparam_index[out - 1] = in;  // lưu lại các biến ở vị trí cơ sở trong từ vựng mới
		for (int i = 0; i < m; i++)
		{
			if (i != out)  // ngoại trừ dòng chứ biến ra
			{
				double k = a[i][in] / a[out][in];
				for (int j = 0; j < n; j++)
				{
					a[i][j] = a[i][j] - k * a[out][j];
				}
			}
		}
		double k = a[out][in] / -1; // đưa hệ số của biến được chọn về -1
		for (int j = 0; j < n; j++)
		{
			a[out][j] /= k;
		}
		loop++;
		if (print == 1)
		{
			cout << "\n";
			cout << "Vong lap thu " << loop << " :\n";
			outputLoop(a, m, n, num_param, constraints, baseparam_index);
		}
	}
	double res[100] = {};
	if (print != 1)
		cout << "\n So buoc lap: " << loop << "\n";
	outputResult(a, m, n, num_param, constraints, res, z, baseparam_index, var_constr);
}
// PHƯƠNG PHÁP 2 PHA
void two_PhaseMethod(double a[][100], int m, int n, int num_param, int constraints, int z, int print, int var_constr[])
{
	// PHA 1
	double b[100][100];
	int p, q;
	// chuyển về ma trận phù hợp để thực hiện pha 1
	convertMatrix2(a, b, m, n, p, q);
	cout << "\n";
	// khởi tạo mảng lưu các index của biến cơ sở
	int baseparam_index[10];
	for (int i = 0; i < m - 1; i++)
	{
		baseparam_index[i] = n + i;
	}

	cout << "\nTu vung ban dau:\n";
	outputLoop_(b, p, q, num_param, constraints, baseparam_index);
	cout << "\n";
	// Buoc xoay dau tien
	int in = 1;
	int loop = 1;
	int out = -1;
	for (int i = 1; i < p; i++)
	{
		if (b[i][0] < 0)
		{
			if (out != -1)
			{
				if (b[i][0] < b[out][0])
				{
					out = i;
				}
			}
			else
				out = i;
		}
	}
	baseparam_index[out - 1] = in - 1;
	for (int i = 0; i < p; i++)
	{
		if (i != out)
		{
			double k = b[i][in] / b[out][in]; //tỷ số giữa hệ số cột chứa biến vào của dòng đang xét và dòng có biến ra
			for (int j = 0; j < q; j++)
			{
				b[i][j] = b[i][j] - k * b[out][j];
			}
		}
	}
	double k = b[out][in] / -1; // đưa hệ số của biến .... về -1
	for (int j = 0; j < q; j++)
	{
		b[out][j] /= k;
	}
	cout << "Vong lap thu " << loop << " :\n";
	outputLoop_(b, p, q, num_param, constraints, baseparam_index);
	cout << "\n";
	// Giải đơn hình cho đến khi pha 1 đạt từ vựng tối ưu
	while (1)
	{
		// khởi tạo biến vào, biến ra
		int in = inputParam(b, q);
		int out;
		if (in != -1) // nếu có biến vào, tiếp tục tìm biến ra
		{
			out = outputParam(b, p, in, baseparam_index);
			if (out == -1) // có vào không ra => VSN
			{
				cout << "Khong co bien ra";
				break;
			}
		}
		else // không có biến vào
		{
			break;
		}
		baseparam_index[out - 1] = in - 1;//
		for (int i = 0; i < p; i++)
		{
			if (i != out)
			{
				double k = b[i][in] / b[out][in]; //tỷ số giữa hệ số cột chứa biến vào của dòng đang xét và dòng có biến ra
				for (int j = 0; j < q; j++)
				{
					b[i][j] = b[i][j] - k * b[out][j];
				}
			}
		}
		double k = b[out][in] / -1; // đưa hệ số của biến  về -1
		for (int j = 0; j < q; j++)
		{
			b[out][j] /= k;
		}
		loop++;
		if (print == 1)
		{
			cout << "\n";
			cout << "Vong lap thu " << loop << " :\n";
			outputLoop_(b, p, q, num_param, constraints, baseparam_index);
			cout << "\n";
		}
	}
	// xét hàm mục tiêu để kiểm tra xem đây là TH có nghiệm hay vô nghiệm
	if (b[0][0] != 0 && b[0][1] == 0) // Trường hợp vô nghiệm: có những biến khác ở hàm mục tiêu ngoài x0
	{
		cout << "Bai toan vo nghiem!";
		return;
	}
	for (int i = 0; i < p; i++)
	{
		for (int j = 1; j < q; j++)
		{
			b[i][j] = b[i][j + 1];
		}
	}
	q--;
	cout << endl;
	// Tìm lại z theo các biến ở vị trí không cơ sở
	double target[100] = {};  // lưu hệ số các biến không cơ sở hàm mục tiêu
	for (int i = 0; i < constraints; i++)
	{
		if (baseparam_index[i] <= num_param) // biến gốc
		{
			int flag = baseparam_index[i];  // lấy chỉ số của biến ở vị trí cơ sở
			// hệ số tại biến đó trong hàm mục tiêu
			double r = a[0][flag];

			for (int k = 0; k < q; k++)
			{
				if (k == flag)
				{
					// xét đến cột của biến thì bỏ qua 
					continue;
				}
				else
				{
					target[k] += (b[i + 1][k] * r);  // cộng dồn các giá trị xi theo các biến cơ sở vào hàm mục tiêu
				}
			}

		}
	}
	// kiểm tra xem những biến nào không là biến cơ sở:
	for (int i = 1; i <= num_param; i++)
	{
		int check = -1;
		for (int j = 0; j < constraints; j++)
		{
			if (i == baseparam_index[j])
			{
				check = 1;
			}
		}
		if (check == -1)
		{
			target[i] += a[0][i];  // cộng thêm giá trị của biến đó vào
		}

	}
	// lưu lại hàm mục tiêu vào ma trận cũ
	for (int i = 0; i < q; i++)
	{
		b[0][i] = target[i];
	}
	cout << "\nBai toan thuc te khi cho x0=0:\n";
	outputLoop(b, p, q, num_param, constraints, baseparam_index);
	// Giải tiếp bài toán bằng pp đơn hình ở pha 2
	while (1)
	{
		// khởi tạo biến vào, biến ra
		in = inputParam(b, q);
		if (in != -1) // nếu có biến vào, tiếp tục tìm biến ra
		{
			out = outputParam(b, p, in, baseparam_index);
			if (out == -1) // có vào không ra => VN
			{
				cout << "Khong co bien ra";
				break;
			}
		}
		else // không có biến vào
		{
			break;
		}
		baseparam_index[out - 1] = in;
		for (int i = 0; i < p; i++)
		{
			if (i != out)
			{
				double k = b[i][in] / b[out][in]; //tỷ số giữa hệ số cột chứa biến vào của dòng đang xét và dòng có biến ra
				for (int j = 0; j < q; j++) // duyệt dòng
				{
					b[i][j] = b[i][j] - k * b[out][j];
				}
			}
		}
		double k = b[out][in] / -1; // đưa hệ số của biến .... về -1
		for (int j = 0; j < q; j++)
		{
			b[out][j] /= k;    // chia các cột trên dòng chứa biến vào cho hệ số của biến được chọn để xoay
		}
		loop++;
		// in các từ vựng ra màn hình khi người dùng yêu cầu
		if (print == 1)
		{
			cout << "\n";
			cout << "Vong lap thu " << loop << ":\n";
			outputLoop(b, p, q, num_param, constraints, baseparam_index);
		}
	}
	double res[100] = {};
	if (print != 1)
		cout << "\n So buoc lap: " << loop << "\n";
	outputResult(b, p, q, num_param, constraints, res, z, baseparam_index, var_constr);
}
