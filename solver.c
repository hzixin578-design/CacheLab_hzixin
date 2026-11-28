#include "solver.h"

void solve(void)
{
    int b = 0;

    /* 1. 找 b */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* 2. 找 s 和 E (绝杀版) */
    int s = -1, E = -1;
    int min_E = 100;

    for (int test_s = 1; test_s <= 9; test_s++) {
        for (int test_E = 1; test_E <= 16; test_E++) {
            int evicted = 0;
            // 测试 10 次，只要有 1 次发生驱逐，就说明满出来了
            for (int iter = 0; iter < 10; iter++) {
                cache_flush();
                // 塞入 test_E + 1 个元素。如果真的 E = test_E，多塞的这 1 个必定会踢走前面 1 个
                for (int i = 0; i <= test_E; i++) {
                    cache_load((uint32_t)i << (b + test_s));
                }
                // 检查前 test_E 个元素里，是不是有哪个被踢了
                for (int i = 0; i < test_E; i++) {
                    if (!cache_load((uint32_t)i << (b + test_s))) {
                        evicted = 1;
                        break;
                    }
                }
                if (evicted) break; // 已经确认发生过驱逐
            }

            if (evicted) {
                if (test_E < min_E) {
                    min_E = test_E;
                    E = test_E;
                    s = test_s;
                }
                break; // 当前 test_s 下最小的 E 找到了
            }
        }
    }

    /* 3. 找 policy (替换策略) */
    int policy = POLICY_LRU;
    if (E > 1) {
        int lru_hits = 0, fifo_hits = 0;
        uint32_t stride = 1u << (b + s);

        for (int iter = 0; iter < 30; iter++) {
            // 独立测试 LRU
            cache_flush();
            for (int i = 0; i < E; i++) cache_load((uint32_t)i * stride);
            cache_load(0);                    // 访问 0 让它变新鲜
            cache_load((uint32_t)E * stride); // 触发驱逐
            if (cache_load(0)) lru_hits++;

            // 独立测试 FIFO
            cache_flush();
            for (int i = 0; i < E; i++) cache_load((uint32_t)i * stride);
            cache_load(0);                    // FIFO 中访问不改变顺序
            cache_load((uint32_t)E * stride); // 触发驱逐
            if (cache_load(stride)) fifo_hits++;
        }

        // 只有全中，才是真正的 LRU 或 FIFO；否则一律是 RANDOM
        if (lru_hits == 30) policy = POLICY_LRU;
        else if (fifo_hits == 30) policy = POLICY_FIFO;
        else policy = POLICY_RANDOM;
    }

    /* 4. 找 write_allocate */
    int write_allocate = 0;
    cache_flush();
    cache_store(0); 
    if (cache_load(0)) {
        write_allocate = 1;
    }

    report(b, s, E, policy, write_allocate);
}
