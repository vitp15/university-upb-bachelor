package org.apd.executor.threadpool.writerpreferred1;

import org.apd.executor.StorageTask;
import org.apd.executor.threadpool.TaskExecuter;
import org.apd.storage.EntryResult;
import org.apd.storage.SharedDatabase;

public class Reader2 implements TaskExecuter {
    private final SharedDatabase sharedDatabase;
    private final StorageTask task;
    private final Synchronization2 instance;

    public Reader2(SharedDatabase sharedDatabase, StorageTask task) {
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
        if (instance.getWriters(task.index()) > 0 || instance.getWaitingWriters(task.index()) > 0) {
            instance.addWaitingReader(task.index());
            instance.getSemEnter(task.index()).release();
            try {
                instance.getSemReader(task.index()).acquire();
            } catch (InterruptedException e) {
                throw new RuntimeException(e);
            }
        }
        instance.addReader(task.index());

        if (instance.getWaitingReaders(task.index()) > 0) {
            instance.decreaseWaitingReader(task.index());
            instance.getSemReader(task.index()).release();
        } else if (instance.getWaitingReaders(task.index()) == 0) {
            instance.getSemEnter(task.index()).release();
        }

        EntryResult result = sharedDatabase.getData(task.index());

        try {
            instance.getSemEnter(task.index()).acquire();
        } catch (InterruptedException e) {
            throw new RuntimeException(e);
        }
        instance.decreaseReader(task.index());
        if (instance.getReaders(task.index()) == 0 && instance.getWaitingWriters(task.index()) > 0) {
            instance.decreaseWaitingWriter(task.index());
            instance.getSemWriter(task.index()).release();
        } else if (instance.getReaders(task.index()) > 0 || instance.getWaitingWriters(task.index()) == 0) {
            instance.getSemEnter(task.index()).release();
        }

        return result;
    }
}
