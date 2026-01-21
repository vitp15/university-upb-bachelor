package org.apd.executor.threadpool.readerpreferred;

import org.apd.executor.StorageTask;
import org.apd.executor.threadpool.TaskExecuter;
import org.apd.storage.EntryResult;
import org.apd.storage.SharedDatabase;

public class Writer1 implements TaskExecuter {
    private final SharedDatabase sharedDatabase;
    private final StorageTask task;
    private final Synchronization1 instance;

    public Writer1(SharedDatabase sharedDatabase, StorageTask task) {
        this.sharedDatabase = sharedDatabase;
        this.task = task;
        this.instance = Synchronization1.getInstance();
    }

    @Override
    public EntryResult execute() {
        try {
            instance.getSemaphoreReadWrite(task.index()).acquire();
        } catch (InterruptedException e) {
            throw new RuntimeException(e);
        }
        EntryResult result = sharedDatabase.addData(task.index(), task.data());;
        instance.getSemaphoreReadWrite(task.index()).release();
        return result;
    }
}
