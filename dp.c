#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIGITS 10
#define MAX_SUM 82

long long dp[MAX_DIGITS + 1][MAX_SUM][2];

int digits[MAX_DIGITS];
int len;

long long countDigitSum(long long x, int target) {
    if (x < 0)
        return 0;

    len = 0;

    while (x > 0) {
        digits[len++] = x % 10;
        x /= 10;
    }

    if (len == 0) {
        digits[len++] = 0;
    }

    for (int i = 0; i < len / 2; i++) {
        int temp = digits[i];
        digits[i] = digits[len - 1 - i];
        digits[len - 1 - i] = temp;
    }

    memset(dp, 0, sizeof(dp));

    dp[0][0][1] = 1;

    for (int pos = 0; pos < len; pos++) {
        for (int sum = 0; sum <= target; sum++) {
            for (int tight = 0; tight <= 1; tight++) {

                if (dp[pos][sum][tight] == 0)
                    continue;

                int limit = tight ? digits[pos] : 9;

                for (int d = 0; d <= limit; d++) {
                    int newSum = sum + d;

                    if (newSum > target)
                        continue;

                    int newTight =
                        tight && (d == digits[pos]);

                    dp[pos + 1][newSum][newTight] +=
                        dp[pos][sum][tight];
                }
            }
        }
    }

    return dp[len][target][0] +
           dp[len][target][1];
}

int main() {
    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("File not found!\n");
        return 1;
    }

    long long L, R;
    int S;

    if (fscanf(file, "%lld %lld %d", &L, &R, &S) != 3) {
        printf("Invalid input!\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    long long result =
        countDigitSum(R, S) -
        countDigitSum(L - 1, S);

    printf("Count: %lld\n", result);

    return 0;
}
