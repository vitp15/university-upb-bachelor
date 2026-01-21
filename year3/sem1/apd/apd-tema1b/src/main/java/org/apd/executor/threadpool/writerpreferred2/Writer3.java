package org.apd.executor.threadpool.writerpreferred2;

import org.apd.executor.StorageTask;
import org.apd.executor.threadpool.TaskExecuter;
import org.apd.storage.EntryResult;
import org.apd.storage.SharedDatabase;

public class Writer3 implements TaskExecuter {
    private final SharedDatabase sharedDatabase;
    private final StorageTask task;
    private final Synchronization3 instance;

    public Writer3(SharedDatabase sharedDatabase, StorageTask task) {
        this.sharedDatabase = sharedDatabase;
        this.task = task;
        this.instance = Synchronization3.getInstance();
    }

    @Override
    public EntryResult execute() {
        synchronized (instance.getMutexEnter(task.index())) {
            while (instance.getReaders(task.index()) > 0 || instance.getWriters(task.index()) > 0) {
                instance.addWaitingWriter(task.index());
                try {
                    instance.getMutexEnter(task.index()).wait();
                } catch (InterruptedException e) {
                    throw new RuntimeException(e);
                }
                instance.decreaseWaitingWriter(task.index());
            }
            instance.addWriter(task.index());
        }

        EntryResult result = sharedDatabase.addData(task.index(), task.data());

        synchronized (instance.getMutexEnter(task.index())) {
            instance.decreaseWriter(task.index());
            instance.getMutexEnter(task.index()).notifyAll();
        }
        return result;
    }
}
