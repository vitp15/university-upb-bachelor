package org.apd.executor.threadpool.writerpreferred1;

import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.Semaphore;

public class Synchronization2 {
    private final ConcurrentHashMap<Integer, Semaphore> semWriter;
    private final ConcurrentHashMap<Integer, Semaphore> semReader;
    private final ConcurrentHashMap<Integer, Semaphore> semEnter;
    private final ConcurrentHashMap<Integer, Integer> readers;
    private final ConcurrentHashMap<Integer, Integer> writers;
    private final ConcurrentHashMap<Integer, Integer> waitingReaders;
    private final ConcurrentHashMap<Integer, Integer> waitingWriters;
    private static final Synchronization2 instance = new Synchronization2();

    private Synchronization2() {
        this.semWriter = new ConcurrentHashMap<>();
        this.semReader = new ConcurrentHashMap<>();
        this.semEnter = new ConcurrentHashMap<>();
        this.readers = new ConcurrentHashMap<>();
        this.writers = new ConcurrentHashMap<>();
        this.waitingReaders = new ConcurrentHashMap<>();
        this.waitingWriters = new ConcurrentHashMap<>();
    }

    public synchronized static Synchronization2 getInstance() {
        return instance;
    }

    public Semaphore getSemWriter(int index) {
        semWriter.putIfAbsent(index, new Semaphore(0));
        return semWriter.get(index);
    }

    public Semaphore getSemReader(int index) {
        semReader.putIfAbsent(index, new Semaphore(0));
        return semReader.get(index);
    }

    public Semaphore getSemEnter(int index) {
        semEnter.putIfAbsent(index, new Semaphore(1));
        return semEnter.get(index);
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
