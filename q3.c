#include <stdio.h>
#include <stdlib.h>

struct Book {
	int ID;
	char title[50];
	float price;
	int quantity;
};

struct Book *allocateBooks(int n) {
	struct Book *books = (struct Book *)malloc(n * sizeof(struct Book));

	return books;
}

void inputBooks(struct Book *books, int n) {
	for (int i = 0; i < n; i++) {
		printf("\nBook %d\n", i + 1);
		printf("ID: ");
		scanf("%d", &books[i].ID);
		printf("Title: ");
		scanf(" %49[^\n]", books[i].title);
		printf("Price: ");
		scanf("%f", &books[i].price);
		printf("Quantity: ");
		scanf("%d", &books[i].quantity);
	}
}

void displayBooks(struct Book *books, int n) {
	printf("\n%-6s %-25s %10s %5s\n", "ID", "Title", "Price", "Qty");
	for (int i = 0; i < n; i++) {
		printf("%-6d %-25s %10.2f %5d\n",
		       books[i].ID, books[i].title, books[i].price, books[i].quantity);
	}
}

float calculateTotalValue(struct Book *books, int n) {
	float sum = 0;

	for (int i = 0; i < n; i++) {
		sum += books[i].price * books[i].quantity;
	}

	return sum;
}

int findMostExpensive(struct Book *books, int n) {
	int maxIndex = 0;

	for (int i = 1; i < n; i++) {
		if (books[i].price > books[maxIndex].price) {
			maxIndex = i;
		}
	}

	return maxIndex;
}

float calculateMedianPrice(struct Book *books, int n) {
	float *temp = (float *)malloc(n * sizeof(float));
	if (temp == NULL) {
		return 0;
	}

	for (int i = 0; i < n; i++) {
		temp[i] = books[i].price;
	}

	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (temp[j] > temp[j + 1]) {
				float swap = temp[j];
				temp[j] = temp[j + 1];
				temp[j + 1] = swap;
			}
		}
	}

	float median;
	if (n % 2 == 1) {
		median = temp[n / 2];
	} else {
		median = (temp[n / 2 - 1] + temp[n / 2]) / 2;
	}

	free(temp);

	return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
	float total = 0;
	*reorderCount = 0;

	for (int i = 0; i < n; i++) {
		if (books[i].quantity < 5) {
			int toOrder = 10 - books[i].quantity;
			float cost = toOrder * books[i].price * 0.8f;
			printf("%s - order %d copies - Rs. %.2f\n", books[i].title, toOrder, cost);
			(*reorderCount)++;
			total += cost;
		}
	}

	return total;
}

int main() {
	int n;
	struct Book *books;

	do {
		printf("Enter the number of books: ");
		scanf("%d", &n);
	} while (n <= 0);

	books = allocateBooks(n);
	if (books == NULL) {
		printf("Memory could not be allocated.\n");
		return 1;
	}

	inputBooks(books, n);
	displayBooks(books, n);

	printf("\nTotal inventory value: Rs. %.2f\n", calculateTotalValue(books, n));

	int maxIndex = findMostExpensive(books, n);
	printf("Most expensive book: %s (Rs. %.2f)\n", books[maxIndex].title, books[maxIndex].price);

	printf("Median price: Rs. %.2f\n", calculateMedianPrice(books, n));

	printf("\nReorder report (stock below 5, restock to 10 copies):\n");
	int reorderCount;
	float reorderCost = calculateReorderCost(books, n, &reorderCount);
	if (reorderCount == 0) {
		printf("No books need to be reordered.\n");
	} else {
		printf("Books to reorder: %d\n", reorderCount);
		printf("Total reorder cost: Rs. %.2f\n", reorderCost);
	}

	free(books);

	return 0;
}
