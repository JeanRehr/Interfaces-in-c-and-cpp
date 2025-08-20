#include <cstdio>
#include <cstdint>

class base {
public:
    virtual uint64_t func1(uint64_t x, uint64_t y) = 0;
    virtual uint64_t func2(uint64_t x, uint64_t y) = 0;
    virtual ~base() {}
};

class derived1 : public base {
public:
    uint64_t r = 0;

    derived1() = default;

    derived1(uint64_t _r) {
            this->r = _r;
    }
    
    ~derived1() = default;

    void set_r(uint64_t _r) {
        this->r = _r;
    }
    
    uint64_t func1(uint64_t x, uint64_t y) override {
        volatile uint64_t a = x;
        volatile uint64_t b = y;

        for (volatile int i = 0; i < 100000; ++i) {
            this->r += (a ^ b) + i;
            a += this->r;
            b -=i;
        }

        return this->r;
    }

    uint64_t func2(uint64_t x, uint64_t y) override {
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

    derived2(uint64_t _r) {
        this->r = _r;
    }
    
    ~derived2() = default;

    void set_r(uint64_t _r) {
        this->r = _r;
    }
    
    uint64_t func1(uint64_t x, uint64_t y) override {
        volatile uint64_t a = x;
        volatile uint64_t b = y;

        for (volatile int i = 0; i < 100000; ++i) {
            this->r += (a & b) + i;
            a += this->r;
            b -=i;
        }

        return this->r;
    }

    uint64_t func2(uint64_t x, uint64_t y) override {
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

class processor {
private:
    base *_base;
    uint64_t r = 0;

public:
    processor(base *_base) : _base(_base) {}
};

int main(void) {
    volatile uint64_t x = 123;
    volatile uint64_t y = 948;
    volatile uint64_t result1 = 0;
    volatile uint64_t result2 = 0;

    

    printf(__FILE_NAME__);
    return 0;
}
