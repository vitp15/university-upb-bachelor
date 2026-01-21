package org.apd.executor.threadpool.readerpreferred;

import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.Semaphore;

public class Synchronization1 {
    private final ConcurrentHashMap<Integer, Semaphore> readWrite;
    private final ConcurrentHashMap<Integer, Object> mutexNumberOfReaders;
    private final ConcurrentHashMap<Integer, Integer> readers;
    private static final Synchronization1 instance = new Synchronization1();

    private Synchronization1() {
        this.readWrite = new ConcurrentHashMap<>();
        this.mutexNumberOfReaders = new ConcurrentHashMap<>();
        this.readers = new ConcurrentHashMap<>();
    }

    public synchronized static Synchronization1 getInstance() {
        return instance;
    }

    public Semaphore getSemaphoreReadWrite(int index) {
        readWrite.putIfAbsent(index, new Semaphore(1));
        return readWrite.get(index);
    }

    public Object getMutex(int index) {
        mutexNumberOfReaders.putIfAbsent(index, new Object());
        return mutexNumberOfReaders.get(index);
    }

    public void addReader(int index) {
        readers.putIfAbsent(index, 0);
        int readers_nr = readers.get(index);
        readers_nr++;
        readers.put(index, readers_nr);
    }

    public void decreaseReader(int index) {
        readers.putIfAbsent(index, 0);
        int readers_nr = readers.get(index);
        readers_nr--;
        readers.put(index, readers_nr);
    }

    public int getReader(int index) {
        readers.putIfAbsent(index, 0);
        return readers.get(index);
    }
}
