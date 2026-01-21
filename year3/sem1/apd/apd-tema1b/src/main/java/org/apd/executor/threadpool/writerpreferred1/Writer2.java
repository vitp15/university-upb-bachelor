package org.apd.executor.threadpool.writerpreferred1;

import org.apd.executor.StorageTask;
import org.apd.executor.threadpool.TaskExecuter;
import org.apd.storage.EntryResult;
import org.apd.storage.SharedDatabase;

public class Writer2 implements TaskExecuter {
    private final SharedDatabase sharedDatabase;
    private final StorageTask task;
    private final Synchronization2 instance;

    public Writer2(SharedDatabase sharedDatabase, StorageTask task) {
        this.sharedDatabase = sharedDatabase;
        this.task = task;
        this.instance = Synchronization2.getInstance();
    }

    @Override
    public EntryResult execute() {
        try {
            instance.getSemEnter(task.index()).acquire();
        } catch (InterruptedException e) {
            throw new RuntimeException(e);
        }
        if (instance.getReaders(task.index()) > 0 || instance.getWriters(task.index()) > 0) {
            instance.addWaitingWriter(task.index());
            instance.getSemEnter(task.index()).release();
            try {
                instance.getSemWriter(task.index()).acquire();
            } catch (InterruptedException e) {
                throw new RuntimeException(e);
            }
        }
        instance.addWriter(task.index());
        instance.getSemEnter(task.index()).release();

        EntryResult result = sharedDatabase.addData(task.index(), task.data());

        try {
            instance.getSemEnter(task.index()).acquire();
        } catch (InterruptedException e) {
            throw new RuntimeException(e);
        }
        instance.decreaseWriter(task.index());
        if (instance.getWaitingReaders(task.index()) > 0 && instance.getWaitingWriters(task.index()) == 0) {
            instance.decreaseWaitingReader(task.index());
            instance.getSemReader(task.index()).release();
        } else if (instance.getWaitingWriters(task.index()) > 0) {
            instance.decreaseWaitingWriter(task.index());
            instance.getSemWriter(task.index()).release();
        } else if (instance.getWaitingReaders(task.index()) == 0 && instance.getWaitingWriters(task.index()) == 0) {
            instance.getSemEnter(task.index()).release();
        }

        return result;
    }
}
