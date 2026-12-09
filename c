#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "KT.h"

void lab13(void)
{
    int n;
    int sum = 0;
    int count = 0;
    int i;
    double average;
    int *A;

    printf("Введите размер массива: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Ошибка размера массива\n");
        return;
    }

    A = malloc(n * sizeof(int));
    if (A == NULL)
    {
        printf("Ошибка выделения памяти\n");
        return;
    }

    printf("Введите элементы массива:\n");
    for (i = 0; i < n; i++)
    {
        if (scanf("%d", &A[i]) != 1)
        {
            free(A);
            return;
        }
    }

    for (i = 0; i < n; i++)
    {
        if (A[i] != 0)
        {
            sum += A[i];
            count++;
        }
    }

    if (count != 0)
    {
        average = (double)sum / count;
        printf("Сумма: %d\n", sum);
        printf("Количество ненулевых: %d\n", count);
        printf("Среднее: %.2f\n", average);
    }
    else
    {
        printf("Все элементы равны нулю\n");
    }

    printf("Элементы массива: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", A[i]);
    }
    printf("\n");

    free(A);
}

void lab14(void)
{
    int n;
    int *a;

    printf("Введите размер массива: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Ошибка размера массива\n");
        return;
    }

    a = malloc(n * sizeof(int));
    if (a == NULL)
    {
        printf("Ошибка выделения памяти\n");
        return;
    }

    printf("Введите элементы массива:\n");
    for (int i = 0; i < n; i++)
    {
        if (scanf("%d", a + i) != 1)
        {
            free(a);
            return;
        }
    }

    rotateRight(a, n);

    printf("Массив после сдвига: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", *(a + i));
    }
    printf("\n");

    free(a);
}

void rotateRight(int *a, int n)
{
    if (n <= 1)
    {
        return;
    }

    int temp = *(a + n - 1);
    for (; n > 1; n--)
    {
        *(a + n - 1) = *(a + n - 2);
    }
    *a = temp;
}

// ========== ЗАДАНИЕ 2.2 ==========
// Вариант 4: Вставка -999 после последнего отрицательного элемента

int insert_after_last_negative(int **arr, int size)
{
    int last_neg = -1;

    // Ищем последний отрицательный элемент
    for (int i = 0; i < size; i++)
    {
        if ((*arr)[i] < 0)
            last_neg = i;
    }

    if (last_neg == -1)
        return size;   // отрицательных нет

    // Увеличиваем размер массива
    int *new_arr = (int*)realloc(*arr, (size + 1) * sizeof(int));
    if (new_arr == NULL)
    {
        printf("Ошибка перевыделения памяти!\n");
        return size;
    }
    *arr = new_arr;

    // Сдвигаем элементы вправо
    for (int i = size; i > last_neg + 1; i--)
    {
        (*arr)[i] = (*arr)[i - 1];
    }

    // Вставляем -999
    (*arr)[last_neg + 1] = -999;

    return size + 1;
}

void lab22(void)
{
    int n;
    int *a;

    printf("Введите размер массива: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Ошибка размера массива\n");
        return;
    }

    a = malloc(n * sizeof(int));
    if (a == NULL)
    {
        printf("Ошибка выделения памяти\n");
        return;
    }

    printf("Введите элементы массива:\n");
    for (int i = 0; i < n; i++)
    {
        if (scanf("%d", &a[i]) != 1)
        {
            free(a);
            return;
        }
    }

    printf("Исходный массив: ");
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");

    int new_size = insert_after_last_negative(&a, n);

    if (new_size > n)
    {
        printf("Массив после вставки -999 после последнего отрицательного:\n");
        for (int i = 0; i < new_size; i++)
            printf("%d ", a[i]);
        printf("\n");
    }
    else
    {
        printf("Отрицательных элементов не найдено. Вставка не выполнена.\n");
    }

    free(a);
}
