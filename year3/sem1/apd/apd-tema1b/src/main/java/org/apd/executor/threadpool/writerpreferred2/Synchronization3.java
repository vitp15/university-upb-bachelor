package org.apd.executor.threadpool.writerpreferred2;

import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.Semaphore;

public class Synchronization3 {
    private final ConcurrentHashMap<Integer, Object> mutexEnter;
    private final ConcurrentHashMap<Integer, Integer> readers;
    private final ConcurrentHashMap<Integer, Integer> writers;
    private final ConcurrentHashMap<Integer, Integer> waitingReaders;
    private final ConcurrentHashMap<Integer, Integer> waitingWriters;
    private static final Synchronization3 instance = new Synchronization3();

    private Synchronization3() {
        this.mutexEnter = new ConcurrentHashMap<>();
        this.readers = new ConcurrentHashMap<>();
        this.writers = new ConcurrentHashMap<>();
        this.waitingReaders = new ConcurrentHashMap<>();
        this.waitingWriters = new ConcurrentHashMap<>();
    }

    public synchronized static Synchronization3 getInstance() {
        return instance;
    }

    public Object getMutexEnter(int index) {
        mutexEnter.putIfAbsent(index, new Object());
        return mutexEnter.get(index);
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

    public int getReaders(int index) {
        readers.putIfAbsent(index, 0);
        return readers.get(index);
    }

    public void addWriter(int index) {
        writers.putIfAbsent(index, 0);
        int writers_nr = writers.get(index);
        writers_nr++;
        writers.put(index, writers_nr);
    }

    public void decreaseWriter(int index) {
        writers.putIfAbsent(index, 0);
        int writers_nr = writers.get(index);
        writers_nr--;
        writers.put(index, writers_nr);
    }

    public int getWriters(int index) {
        writers.putIfAbsent(index, 0);
        return writers.get(index);
    }

    public void addWaitingReader(int index) {
        waitingReaders.putIfAbsent(index, 0);
        int waitingReaders_nr = waitingReaders.get(index);
        waitingReaders_nr++;
        waitingReaders.put(index, waitingReaders_nr);
    }

    public void decreaseWaitingReader(int index) {
        waitingReaders.putIfAbsent(index, 0);
        int waitingReaders_nr = waitingReaders.get(index);
        waitingReaders_nr--;
        waitingReaders.put(index, waitingReaders_nr);
    }

    public int getWaitingReaders(int index) {
        waitingReaders.putIfAbsent(index, 0);
        return waitingReaders.get(index);
    }

    public void addWaitingWriter(int index) {
        waitingWriters.putIfAbsent(index, 0);
        int waitingWriters_nr = waitingWriters.get(index);
        waitingWriters_nr++;
        waitingWriters.put(index, waitingWriters_nr);
    }

    public void decreaseWaitingWriter(int index) {
        waitingWriters.putIfAbsent(index, 0);
        int waitingWriters_nr = waitingWriters.get(index);
        waitingWriters_nr--;
        waitingWriters.put(index, waitingWriters_nr);
    }

    public int getWaitingWriters(int index) {
        waitingWriters.putIfAbsent(index, 0);
        return waitingWriters.get(index);
    }
}
