#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#define N 10
#define M 100
#define MAXN 100

float set_even_to_one(float x, int index);
float srednee(float* arr, int n);
double tabf(double x);
double sump(double* arr, int n);
double sumn(double* arr, int n);
int countp(double* arr, int n);
int countn(double* arr, int n);
double min_avg_two_adjacent(int* arr, int n);

int main()
{
    int choice, i;
    float A[N], B[N], temp, avg1;
    double masM[M], x, h, sp, sn, avgp;
    int cp, cn;
    int C[MAXN], n3;
    double res3;

    setlocale(LC_CTYPE, "RUS");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 11 =====\n");
        printf("1 - Задание 1 (Вариант 9: четные индексы -> 1)\n");
        printf("2 - Задание 2 (Вариант 9: y = x^3 + 3x^2 - 3 на [2; 4])\n");
        printf("3 - Задание 3 (ДЗ: Вариант 21 - мин. среднее двух соседних)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1) 
        {
            printf("Ошибка: введите целое число\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            printf("\nЗадание 1:\n");
            for (i = 0; i < N; i++)
            {
                printf("a[%d] = ", i + 1);
                scanf("%f", &temp);
                A[i] = temp;
                B[i] = set_even_to_one(A[i], i);
            }

            printf("\n| индекс | исходное значение | новое значение |\n");
            printf("---------------------------------------------\n");
            for (i = 0; i < N; i++)
            {
                printf("| %6d | %17.2f | %14.2f |\n", i, A[i], B[i]);
            }

            avg1 = srednee(B, N);
            printf("Среднее арифметическое: %.2f\n", avg1);
            break;

        case 2:
            printf("\nЗадание 2:\n");
           
            double start = 2.0, end = 4.0;
            h = (end - start) / (M - 1);
            for (i = 0; i < M; i++)
            {
                x = start + i * h;
                masM[i] = tabf(x);
            }

            printf("Массив masM[%d]:\n", M);
            for (i = 0; i < M; i++)
            {
                printf("%10.4lf", masM[i]);
                if ((i + 1) % 5 == 0) printf("\n");
            }

            sp = sump(masM, M);
            sn = sumn(masM, M);
            cp = countp(masM, M);
            cn = countn(masM, M);
            avgp = (cp > 0) ? (sp / cp) : 0.0;

            printf("\nИмя массива: masM; сумма полож.: %.4lf; сумма отриц.: %.4lf; кол-во полож.: %d; кол-во отриц.: %d; среднее полож.: %.4lf\n",
                sp, sn, cp, cn, avgp);
            break;

        case 3:
            printf("\nЗадание 3:\n");
            printf("Введите размер массива n (1..%d): ", MAXN);
            if (scanf("%d", &n3) != 1 || n3 < 2 || n3 > MAXN)
            {
                printf("Ошибка: неверный размер массива\n");
                while (getchar() != '\n');
            }
            else
            {
                printf("Введите %d целых чисел:\n", n3);
                for (i = 0; i < n3; i++)
                {
                    scanf("%d", &C[i]);
                }
                res3 = min_avg_two_adjacent(C, n3);
                
                printf("Наименьшее среднее двух соседних элементов: %.2lf\n", res3);
            }
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню\n");
            break;
        }
    } while (choice != 0);

    return 0;
}

float set_even_to_one(float x, int index)
{
    if (index % 2 == 0) return 1.0f;
    return x;
}

float srednee(float* arr, int n)
{
    int i; float s = 0.0f;
    for (i = 0; i < n; i++) s += arr[i];
    return s / n;
}

double tabf(double x)
{
    return pow(x, 3) + 3.0 * pow(x, 2) - 3.0;
}
double sump(double* arr, int n)
{
    int i; double s = 0.0;
    for (i = 0; i < n; i++) if (arr[i] > 0.0) s += arr[i];
    return s;
}

double sumn(double* arr, int n)
{
    int i; double s = 0.0;
    for (i = 0; i < n; i++) if (arr[i] < 0.0) s += arr[i];
    return s;
}

int countp(double* arr, int n)
{
    int i, k = 0;
    for (i = 0; i < n; i++) if (arr[i] > 0.0) k++;
    return k;
}

int countn(double* arr, int n)
{
    int i, k = 0;
    for (i = 0; i < n; i++) if (arr[i] < 0.0) k++;
    return k;
}

double min_avg_two_adjacent(int* arr, int n)
{
    if (n < 2) return 0.0;
    double min_avg = (arr[0] + arr[1]) / 2.0;

    for (int i = 1; i < n - 1; i++)
    {
        double current_avg = (arr[i] + arr[i + 1]) / 2.0;
        if (current_avg < min_avg) min_avg = current_avg;
    }
    return min_avg;
}