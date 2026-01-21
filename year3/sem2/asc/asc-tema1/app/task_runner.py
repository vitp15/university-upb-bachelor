"""
My ThreadPool implemented there
"""

import os
import json
import logging
from threading import Thread, Semaphore
from flask import jsonify
from app.utils import Task

logger = logging.getLogger('my_logger')

class TaskRunner(Thread):
    """
    TaskRunner class
    """
    def __init__(self, thread_pool):
        Thread.__init__(self)
        self.thread_pool = thread_pool

    def run(self):
        """
        Run the tasks in a while loop
        get the task from the ThreadPool tasks list
        """
        logger.debug("Thread at barrier")
        self.thread_pool.barrier.wait() # wait until data from csv will be read
        logger.debug("csv loaded going next from barrier")
        while True:
            self.thread_pool.tasks_sem.acquire()
            task = self.thread_pool.tasks.pop(0)
            with open(ThreadPool.database + f"job_id_{task.job_id}",
                        "w", encoding="utf8") as f:
                json.dump({"status": "done", "data": task.func(task.request)}, f)
            self.thread_pool.done_jobs.append(task.job_id) # append is thread safe already

class ThreadPool:
    """
    ThreadPool class
    """
    job_id = 0
    database = './results/'

    def __init__(self, my_barrier):
        self.__clear_dir()
        self.tasks_sem: Semaphore = Semaphore(0)
        self.tasks: list[Task] = []
        self.running: bool = True
        self.done_jobs: list[int] = []
        # If the env var is defined, that is the number of threads to be used by the thread pool
        # Otherwise, it is that hardware concurrency allows (all this are in MyBarrier __init__)
        self.nr_tasks = my_barrier.num_threads - 1
        self.barrier = my_barrier
        self.threads: list[TaskRunner] = []
        logger.debug("num threads: %s", self.nr_tasks)

    def submit(self, task: Task):
        """
        Submit a task to ThreadPool
        """
        if self.running:
            task.job_id = ThreadPool.job_id
            self.tasks.append(task)
            self.tasks_sem.release()
            res = jsonify({'job_id': f'job_id_{ThreadPool.job_id}'})
            ThreadPool.job_id += 1
            logger.info("submited task %s", task.job_id)
            return res
        raise StopIteration('ThreadPool are not running, you cannot submit more tasks')

    def __clear_dir(self):
        """
        Remove all files from database folder
        """
        for filename in os.listdir(ThreadPool.database):
            file_path = os.path.join(ThreadPool.database, filename)
            if os.path.isfile(file_path):
                os.remove(file_path)
        logger.debug("results folder cleared")

    def start(self):
        """
        Start the TreadPool to work
        """
        logger.debug("ThreadPool start")
        for i in range(self.nr_tasks):
            self.threads.append(TaskRunner(self))
            self.threads[i].start()

    def shutdown(self):
        """
        Shutdown the ThreadPool
        """
        logger.debug("Shutdown ThreadPool")
        self.running = False
        return len(self.tasks)
