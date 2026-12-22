#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define CUTOFF 20

void zamijeni(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void exchangeSort(int a[], int n)
{
    int i, j;

    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (a[i] > a[j])
                zamijeni(&a[i], &a[j]);
}

void selectionSort(int a[], int n)
{
    int i, j, min;

    for (i = 0; i < n - 1; i++)
    {
        min = i;

        for (j = i + 1; j < n; j++)
            if (a[j] < a[min])
                min = j;

        zamijeni(&a[i], &a[min]);
    }
}

void insertionSort(int a[], int n)
{
    int i, j, temp;

    for (i = 1; i < n; i++)
    {
        temp = a[i];
        j = i - 1;

        while (j >= 0 && a[j] > temp)
        {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = temp;
    }
}

void bubbleSort(int a[], int n)
{
    int i, j;

    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1])
                zamijeni(&a[j], &a[j + 1]);
}

void shellSort(int a[], int n)
{
    int i, j, gap, temp;

    for (gap = n / 2; gap > 0; gap /= 2)
    {
        for (i = gap; i < n; i++)
        {
            temp = a[i];

            for (j = i; j >= gap && a[j - gap] > temp; j -= gap)
                a[j] = a[j - gap];

            a[j] = temp;
        }
    }
}

void quickSort(int a[], int lijevo, int desno)
{
    int i, j, pivot;

    if (lijevo + CUTOFF <= desno)
    {
        i = lijevo;
        j = desno;
        pivot = a[(lijevo + desno) / 2];

        while (i <= j)
        {
            while (a[i] < pivot)
                i++;

            while (a[j] > pivot)
                j--;

            if (i <= j)
            {
                zamijeni(&a[i], &a[j]);
                i++;
                j--;
            }
        }

        if (lijevo < j)
            quickSort(a, lijevo, j);

        if (i < desno)
            quickSort(a, i, desno);
    }
    else
    {
        insertionSort(a + lijevo, desno - lijevo + 1);
    }
}

void quickSortPoziv(int a[], int n)
{
    quickSort(a, 0, n - 1);
}

void merge(int a[], int pomocni[], int lijevo, int sredina, int desno)
{
    int i = lijevo;
    int j = sredina + 1;
    int k = lijevo;

    while (i <= sredina && j <= desno)
    {
        if (a[i] <= a[j])
            pomocni[k++] = a[i++];
        else
            pomocni[k++] = a[j++];
    }

    while (i <= sredina)
        pomocni[k++] = a[i++];

    while (j <= desno)
        pomocni[k++] = a[j++];

    for (i = lijevo; i <= desno; i++)
        a[i] = pomocni[i];
}

void mergeSortRekurzija(int a[], int pomocni[], int lijevo, int desno)
{
    int sredina;

    if (lijevo < desno)
    {
        sredina = (lijevo + desno) / 2;

        mergeSortRekurzija(a, pomocni, lijevo, sredina);
        mergeSortRekurzija(a, pomocni, sredina + 1, desno);

        merge(a, pomocni, lijevo, sredina, desno);
    }
}

void mergeSort(int a[], int n)
{
    int* pomocni = malloc(n * sizeof(int));

    if (pomocni == NULL)
        return;

    mergeSortRekurzija(a, pomocni, 0, n - 1);

    free(pomocni);
}

void testSort(char naziv[], void (*sort)(int[], int),
    int original[], int kopija[], int n)
{
    int i;
    DWORD pocetak, kraj;

    for (i = 0; i < n; i++)
        kopija[i] = original[i];

    pocetak = GetTickCount();

    sort(kopija, n);

    kraj = GetTickCount();

    printf("%-18s %lu ms\n", naziv, (unsigned long)(kraj - pocetak));
}

int main()
{
    int velicine[] = { 100, 1000, 10000, 100000 };
    int t, i, n;

    srand(time(NULL));

    for (t = 0; t < 4; t++)
    {
        n = velicine[t];

        int* original = malloc(n * sizeof(int));
        int* kopija = malloc(n * sizeof(int));

        if (original == NULL || kopija == NULL)
            return 1;

        for (i = 0; i < n; i++)
            original[i] = rand();

        printf("\nBroj elemenata: %d\n", n);
        printf("-----------------------------\n");

        testSort("Exchange sort", exchangeSort, original, kopija, n);
        testSort("Selection sort", selectionSort, original, kopija, n);
        testSort("Insertion sort", insertionSort, original, kopija, n);
        testSort("Bubble sort", bubbleSort, original, kopija, n);
        testSort("Shellsort", shellSort, original, kopija, n);
        testSort("Quicksort", quickSortPoziv, original, kopija, n);
        testSort("Mergesort", mergeSort, original, kopija, n);

        free(original);
        free(kopija);
    }

    return 0;
}


/*
Testiranjem nad nizovima razlicitih velicina usporedili smo njihovu brzinu izvodenja. 
Uocili smo da su jednostavniji algoritmi poput Bubble, Selection i 
Insertion sorta sporiji kod veceg broja elemenata, dok su Quicksort i Mergesort znatno brzi. 
Zakljucili smo da izbor algoritma sortiranja znacajno utjece na ucinkovitost programa, posebno kod velikih nizova.
*/