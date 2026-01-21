"""
Task class used to add a task in ThreadPool
"""
import os
from threading import Lock, Semaphore

class Task:
    """
    Task class
    """
    def __init__(self, func, request):
        self.func = func
        self.request = request
        self.job_id = -1

    def __str__(self):
        return self.request

    def __len__(self):
        return 1

class MyBarrier():
    """
    MyBarrier class
    """
    def __init__(self):
        try:
            self.nr_tasks = os.environ['TP_NUM_OF_THREADS']
        except KeyError:
            self.nr_tasks = os.cpu_count()
        self.num_threads = self.nr_tasks + 1
        self.count_threads = self.num_threads
        self.count_lock = Lock()
        self.threads_sem = Semaphore(0)

    def wait(self):
        """
        Wait for all threads to reach the barrier
        """
        with self.count_lock:
            self.count_threads -= 1
            if self.count_threads == 0:
                for _ in range(self.num_threads):
                    self.threads_sem.release()
        self.threads_sem.acquire()

    def __str__(self):
        return f"MyBarrier with {self.num_threads} threads"
