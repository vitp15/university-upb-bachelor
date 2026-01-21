package org.apd.executor.threadpool;

import org.apd.executor.LockType;
import org.apd.executor.StorageTask;
import org.apd.executor.threadpool.readerpreferred.Reader1;
import org.apd.executor.threadpool.readerpreferred.Writer1;
import org.apd.executor.threadpool.writerpreferred1.Reader2;
import org.apd.executor.threadpool.writerpreferred1.Writer2;
import org.apd.executor.threadpool.writerpreferred2.Reader3;
import org.apd.executor.threadpool.writerpreferred2.Writer3;
import org.apd.storage.EntryResult;
import org.apd.storage.SharedDatabase;

import java.util.ArrayList;
import java.util.List;

public class ThreadPoolWorker extends Thread {
    private final ThreadPool threadPool;
    private StorageTask task;
    private final LockType lockType;
    private final SharedDatabase sharedDatabase;
    private final List<EntryResult> results;

    public ThreadPoolWorker(ThreadPool threadPool, LockType lockType, SharedDatabase sharedDatabase) {
        this.threadPool = threadPool;
        this.lockType = lockType;
        this.sharedDatabase = sharedDatabase;
        results = new ArrayList<>();
    }

    @Override
    public void run() {
        task = threadPool.getTask();
        while (task != null) {
            if (task.isWrite()) {
                if (lockType == LockType.ReaderPreferred) {
                    results.add(new Writer1(sharedDatabase, task).execute());
                } else if (lockType == LockType.WriterPreferred1) {
                    results.add(new Writer2(sharedDatabase, task).execute());
                } else if (lockType == LockType.WriterPreferred2) {
                    results.add(new Writer3(sharedDatabase, task).execute());
                }
            } else {
                if (lockType == LockType.ReaderPreferred) {
                    results.add(new Reader1(sharedDatabase, task).execute());
                } else if (lockType == LockType.WriterPreferred1) {
                    results.add(new Reader2(sharedDatabase, task).execute());
                } else if (lockType == LockType.WriterPreferred2) {
                    results.add(new Reader3(sharedDatabase, task).execute());
                }
            }
            task = threadPool.getTask();
        }
    }

    public List<EntryResult> getResults() {
        return results;
    }
}
