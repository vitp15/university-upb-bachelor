package org.apd.executor.threadpool;

import org.apd.executor.LockType;
import org.apd.executor.StorageTask;
import org.apd.storage.EntryResult;
import org.apd.storage.SharedDatabase;

import java.util.ArrayList;
import java.util.LinkedList;
import java.util.List;
import java.util.Queue;

public class ThreadPool {
    private final Queue<StorageTask> tasks;
    private final int numberOfThreads;
    private final LockType lockType;
    private final ArrayList<ThreadPoolWorker> threads;
    private final SharedDatabase sharedDatabase;
    private boolean acceptNewTasks;

    public ThreadPool(int numberOfThreads, LockType lockType, SharedDatabase sharedDatabase) {
        this.tasks = new LinkedList<>();
        this.numberOfThreads = numberOfThreads;
        this.lockType = lockType;
        this.threads = new ArrayList<>(numberOfThreads);
        this.sharedDatabase = sharedDatabase;
        this.acceptNewTasks = true;
    }

    public void execute() {
        for (int i = 0; i < numberOfThreads; i++) {
            threads.add(i, new ThreadPoolWorker(this, lockType, sharedDatabase));
            threads.get(i).start();
        }
    }

    public List<EntryResult> shutdown() {
        acceptNewTasks = false;
        synchronized (this) {
            notifyAll();
        }
        ArrayList<EntryResult> results = new ArrayList<>();
        for (int i = 0; i < numberOfThreads; i++) {
            try {
                threads.get(i).join();
                results.addAll(threads.get(i).getResults());
            } catch (InterruptedException e) {
                throw new RuntimeException(e);
            }
        }
        return results;
    }

    // get task to solve (if there is no task wait until all threads finish maybe they will add new tasks)
    // if no more tasks after all threads finished, finish all threads by returning null as task
    public synchronized StorageTask getTask() {
        StorageTask storageTask = tasks.poll();
        if (storageTask == null && acceptNewTasks) {
            try {
                wait();
                return getTask();
            } catch (InterruptedException e) {
                throw new RuntimeException(e);
            }
        }
        return storageTask;
    }

    public synchronized void addStorageTask(StorageTask task) {
        if (!acceptNewTasks) {
            return;
        }
        tasks.add(task);
        notify();
    }
}
