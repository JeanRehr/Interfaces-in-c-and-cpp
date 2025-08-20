#include <cstdint>
#include <cstdio>

class base {
public:
    virtual uint64_t func1_fn(uint64_t x, uint64_t y) = 0;
    virtual uint64_t func2_fn(uint64_t x, uint64_t y) = 0;
    base() = default;
    virtual ~base() = default;
};

class derived1 : public base {
public:
    uint64_t r = 0;

    derived1() = default;

    derived1(uint64_t r) {
        this->r = r;
    }

    ~derived1() = default;

    void set_r(uint64_t _r) {
        this->r = _r;
    }

    uint64_t func1_fn(uint64_t x, uint64_t y) override {
        volatile uint64_t a = x;
        volatile uint64_t b = y;

        for (volatile int i = 0; i < 100000; ++i) {
            this->r += (a ^ b) + i;
            a += this->r;
            b -= i;
        }

        return this->r;
    }

    uint64_t func2_fn(uint64_t x, uint64_t y) override {
        volatile uint64_t a = x;
        volatile uint64_t b = y;

        for (volatile int i = 0; i < 100000; ++i) {
            this->r += (a & b) + i;
            this->r += (a ^ b) - i;
            a += this->r;
            b -= i;
        }

        return this->r;
    }

};

class derived2 : public base {
public:
    uint64_t r = 0;

    derived2() = default;

    derived2(uint64_t r) {
        this->r = r;
    }

    ~derived2() = default;

    void set_r(uint64_t _r) {
        this->r = _r;
    }

    uint64_t func1_fn(uint64_t x, uint64_t y) override {
        volatile uint64_t a = x;
        volatile uint64_t b = y;

        for (volatile int i = 0; i < 100000; ++i) {
            this->r += (a & b) + i;
            a += this->r;
            b -= i;
        }

        return this->r;
    }

    uint64_t func2_fn(uint64_t x, uint64_t y) override {
        volatile uint64_t a = x;
        volatile uint64_t b = y;

        for (volatile int i = 0; i < 100000; ++i) {
            this->r += (a | b) + i;
            this->r += (a & b) - i;
            a += this->r;
            b -= i;
        }

        return this->r;
    }

};

int main(void) {
    volatile uint64_t x = 123;
    volatile uint64_t y = 948;
    volatile uint64_t result1 = 0;
    volatile uint64_t result2 = 0;

    base **darr = new base*[100000];

    for (volatile int i = 0; i < 100000; ++i) {
        if (i % 2 == 0) {
            darr[i] = new derived1(i);
        } else {
            darr[i] = new derived2(i);
        }
    }

    volatile int idx = 0;
    for (volatile int i = 0; i < 100000; i++) {
        if (i % 2 == 0) {
            result1 += darr[idx]->func1_fn(x, y);
        } else {
            result2 += darr[idx]->func2_fn(x, y);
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
            /*
            derived1* d = dynamic_cast<derived1*>(darr[i]);
            if (d) {
                printf("Position %d, derived1, value of field: %lu\n", i, d->r);
            }
            */
            auto d = static_cast<derived1*>(darr[i]);
            printf("Position %d, derived1, value of field: %lu\n", i, d->r);
        } else {
            /*
            derived2* d = dynamic_cast<derived2*>(darr[i]);
            if (d) {
                printf("Position %d, derived2, value of field: %lu\n", i, d->r);
            }
            */
            auto d = static_cast<derived2*>(darr[i]);
            printf("Position %d, derived2, value of field: %lu\n", i, d->r);
        }
    }

    for (volatile int i = 0; i < 100000; ++i) {
        delete darr[i];
    }

    delete[] darr;

    printf(__FILE_NAME__);
    return 0;
}
