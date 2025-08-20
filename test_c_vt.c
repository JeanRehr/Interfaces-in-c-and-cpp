#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct base;

typedef uint64_t (*func1)(struct base*, uint64_t, uint64_t);
typedef uint64_t (*func2)(struct base*, uint64_t, uint64_t);

struct base_vtable {
    func1 func1_fn;
    func2 func2_fn;
};

struct base {
    const struct base_vtable *vtable;
};

struct derived1 {
    struct base b;
    uint64_t r;
};

struct derived1 derived1_init(uint64_t r, const struct base_vtable *vt) {
    struct derived1 d = {0};
    d.b.vtable = vt;
    d.r = r;
    return d;
}

static uint64_t derived1_func1_fn(struct base *base, uint64_t x, uint64_t y) {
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

static uint64_t derived1_func2_fn(struct base *base, uint64_t x, uint64_t y) {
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

static const struct base_vtable derived1_vt = {
    .func1_fn = derived1_func1_fn,
    .func2_fn = derived1_func2_fn
};

struct derived2 {
    struct base b;
    uint64_t r;
};

struct derived2 derived2_init(uint64_t r, const struct base_vtable *vt) {
    struct derived2 d = {0};
    d.r = r;
    d.b.vtable = vt;
    return d;
}

static uint64_t derived2_func1_fn(struct base *base, uint64_t x, uint64_t y) {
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

static uint64_t derived2_func2_fn(struct base *base, uint64_t x, uint64_t y) {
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

static const struct base_vtable derived2_vt = {
    .func1_fn = derived2_func1_fn,
    .func2_fn = derived2_func2_fn
};

int main(void) {
    uint64_t x = 123;
    uint64_t y = 948;
    uint64_t result1 = 0;
    uint64_t result2 = 0;

    struct base **darr = malloc(sizeof(struct base *) * 100000);

    for (volatile int i = 0; i < 100000; i++) {
        if (i % 2 == 0) {
            struct derived1 *d = malloc(sizeof(struct derived1));
            *d = derived1_init(i, &derived1_vt);
            darr[i] = (struct base *)d;
        } else {
            struct derived2 *d = malloc(sizeof(struct derived2));
            *d = derived2_init(i, &derived2_vt);
            darr[i] = (struct base *)d;
        }
    }

    int idx = 0;
    for (volatile int i = 0; i < 100000; i++) {
        if (i % 2 == 0) {
            result1 += darr[idx]->vtable->func1_fn(darr[idx], x, y);
        } else {
            result2 += darr[idx]->vtable->func2_fn(darr[idx], x, y);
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
