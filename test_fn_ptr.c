#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct base;

typedef uint64_t (*func1)(struct base*, uint64_t, uint64_t);
typedef uint64_t (*func2)(struct base*, uint64_t, uint64_t);

struct base {
    func1 func1_fn;
    func2 func2_fn;
};

struct derived1 {
    struct base b;
    uint64_t r;
};

struct derived1 derived1_init(uint64_t r, func1 func1_param, func2 func2_param) {
    struct derived1 d = {0};
    d.r = r;
    d.b.func1_fn = func1_param;
    d.b.func2_fn = func2_param;
    return d;
}

uint64_t derived1_func1_fn(struct base *base, uint64_t x, uint64_t y) {
    struct derived1 *d = (struct derived1 *)base;
    volatile uint64_t a = x;
    volatile uint64_t b = y;

    for (volatile int i = 0; i < 100000; ++i) {
        d->r += (a ^ b) + i;
        a += d->r;
        b -= i;
    }

    return d->r;
}

uint64_t derived1_func2_fn(struct base *base, uint64_t x, uint64_t y) {
    struct derived1 *d = (struct derived1 *)base;
    volatile uint64_t a = x;
    volatile uint64_t b = y;

    for (volatile int i = 0; i < 100000; ++i) {
        d->r += (a & b) + i;
        d->r += (a ^ b) - i;
        a += d->r;
        b -= i;
    }

    return d->r;
}

struct derived2 {
    struct base b;
    uint64_t r;
};

struct derived2 derived2_init(uint64_t r, func1 func1_param, func2 func2_param) {
    struct derived2 d = {0};
    d.r = r;
    d.b.func1_fn = func1_param;
    d.b.func2_fn = func2_param;
    return d;
}

uint64_t derived2_func1_fn(struct base *base, uint64_t x, uint64_t y) {
    struct derived2 *d = (struct derived2 *)base;
    volatile uint64_t a = x;
    volatile uint64_t b = y;

    for (volatile int i = 0; i < 100000; ++i) {
        d->r += (a & b) + i;
        a += d->r;
        b -= i;
    }

    return d->r;
}

uint64_t derived2_func2_fn(struct base *base, uint64_t x, uint64_t y) {
    struct derived2 *d = (struct derived2 *)base;
    volatile uint64_t a = x;
    volatile uint64_t b = y;

    for (volatile int i = 0; i < 100000; ++i) {
        d->r += (a | b) + i;
        d->r += (a & b) - i;
        a += d->r;
        b -= i;
    }

    return d->r;
}

int main(void) {
    volatile uint64_t x = 123;
    volatile uint64_t y = 948;
    volatile uint64_t result1 = 0;
    volatile uint64_t result2 = 0;

    struct base **darr = malloc(sizeof(struct base*) * 100000);

    for (volatile int i = 0; i < 100000; i++) {
        if (i % 2 == 0) {
            struct derived1 *d = malloc(sizeof(struct derived1));
            *d = derived1_init(i, derived1_func1_fn, derived1_func2_fn);
            darr[i] = (struct base *)d;
        } else {
            struct derived2 *d = malloc(sizeof(struct derived2));
            *d = derived2_init(i, derived2_func1_fn, derived2_func2_fn);
            darr[i] = (struct base *)d;
        }
    }

    volatile int idx = 0;
    for (volatile int i = 0; i < 100000; i++) {
        if (i % 2 == 0) {
            result1 += darr[idx]->func1_fn(darr[idx], x, y);
        } else {
            result2 += darr[idx]->func2_fn(darr[idx], x, y);
        }

        x = result1;
        y = result2;

        if (idx >= 99999) {
            idx = 0;
        }

        idx++;
    }

    printf("Result1: %llu\n", (unsigned long long)result1);
    printf("Result2: %llu\n", (unsigned long long)result2);

    for (volatile int i = 0; i < 100000; ++i) {
        if (i % 2 == 0) {
            struct derived1 *d = (struct derived1 *)darr[i];
            printf("Position %d, struct derived1, value of field: %lu\n", i, d->r);
        } else {
            struct derived2 *d = (struct derived2 *)darr[i];
            printf("Position %d, struct derived2, value of field: %lu\n", i, d->r);
        }
    }

    for (volatile int i = 0; i < 100000; ++i) {
        free(darr[i]);
    }

    free(darr);

    printf(__FILE_NAME__);
    return 0;
}
