// OwariAishite - A C++ framework for graphics and simulation
// Licensed under the MIT License (see LICENSE file for details)

#pragma once



#include <queue>
#include <thread>
#include <future>


namespace owari::performance
{
    class TaskGroup
    {
    public:
        explicit TaskGroup(size_t count)
            : remaining(count), promise(std::make_shared<std::promise<void> >())
        {
        }

        void task_done()
        {
            if (--remaining == 0)
            {
                promise->set_value();
            }
        }

        std::shared_future<void> get_future() const
        {
            return promise->get_future().share();
        }

    private:
        std::atomic<size_t> remaining;
        std::shared_ptr<std::promise<void> > promise;
    };


    class ThreadPool
    {
    public:
        explicit ThreadPool(size_t max_threads) : stop(false)
        {
            for (size_t i = 0; i < max_threads; ++i)
            {
                workers.emplace_back([this] {
                    for (;;)
                    {
                        std::function<void()> task; {
                            std::unique_lock lock(this->queue_mutex);
                            this->condition.wait(lock, [this] {
                                return this->stop || !this->tasks.empty();
                            });
                            if (this->stop && this->tasks.empty()) return;
                            task = std::move(this->tasks.front());
                            this->tasks.pop();
                        }

                        task(); // 执行任务
                    }
                });
            }
        }

        template<class F, class... Args>
        auto enqueue(F &&f, Args &&... args) -> std::future<decltype(f(args...))>
        {
            using return_type = decltype(f(args...));

            auto task = std::make_shared<std::packaged_task<return_type()> >(
                // [f=std::forward<F>(f), ... args=std::forward<Args>(args)]() mutable {
                //    return f(std::forward<Args>(args)...);
                // }
                std::bind(std::forward<F>(f), std::forward<Args>(args)...)
            );
            std::future<return_type> res = task->get_future();
            {
                std::unique_lock lock(queue_mutex);
                if (stop) throw std::runtime_error("enqueue on stopped ThreadPool");
                tasks.emplace([task] { (*task)(); });
            }
            condition.notify_one();
            return res;
        }


        template<class F, class... Args>
        auto enqueue_group(TaskGroup &group, F &&f, Args &&... args)
        {
            {
                auto wrapper = [task = std::bind(std::forward<F>(f), std::forward<Args>(args)...), &group] {
                    task();
                    group.task_done();
                };
                std::unique_lock lock(queue_mutex);
                if (stop) throw std::runtime_error("enqueue on stopped ThreadPool");
                tasks.emplace(std::move(wrapper));
            }
            condition.notify_one();
        }

        ~ThreadPool()
        { {
                // 通知所有线程退出
                std::unique_lock lock(queue_mutex);
                stop = true;
            }
            condition.notify_all();
            for (std::thread &worker: workers) worker.join();
        }

    private:
        std::vector<std::thread> workers;
        std::queue<std::function<void()> > tasks;

        std::mutex queue_mutex;
        std::condition_variable condition;
        bool stop;
    };
}
