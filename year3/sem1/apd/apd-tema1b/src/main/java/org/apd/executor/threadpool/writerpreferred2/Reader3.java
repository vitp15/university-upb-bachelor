package org.apd.executor.threadpool.writerpreferred2;

import org.apd.executor.StorageTask;
import org.apd.executor.threadpool.TaskExecuter;
import org.apd.storage.EntryResult;
import org.apd.storage.SharedDatabase;

public class Reader3 implements TaskExecuter {
    private final SharedDatabase sharedDatabase;
    private final StorageTask task;
    private final Synchronization3 instance;

    public Reader3(SharedDatabase sharedDatabase, StorageTask task) {
        this.sharedDatabase = sharedDatabase;
        this.task = task;
        this.instance = Synchronization3.getInstance();
    }

    @Override
    public EntryResult execute() {
        synchronized (instance.getMutexEnter(task.index())) {
            while (instance.getWriters(task.index()) > 0 || instance.getWaitingWriters(task.index()) > 0) {
                instance.addWaitingReader(task.index());
                try {
                    instance.getMutexEnter(task.index()).wait();
                } catch (InterruptedException e) {
                    throw new RuntimeException(e);
                }
                instance.decreaseWaitingReader(task.index());
            }
            instance.addReader(task.index());
        }

        EntryResult result = sharedDatabase.getData(task.index());

        synchronized (instance.getMutexEnter(task.index())) {
            instance.decreaseReader(task.index());
            if (instance.getReaders(task.index()) == 0) {
                instance.getMutexEnter(task.index()).notifyAll();
            }
        }
        return result;
    }
}
