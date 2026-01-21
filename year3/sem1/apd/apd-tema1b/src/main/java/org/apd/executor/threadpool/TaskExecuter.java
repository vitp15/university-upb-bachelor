package org.apd.executor.threadpool;

import org.apd.storage.EntryResult;

public interface TaskExecuter {
    EntryResult execute();
}
