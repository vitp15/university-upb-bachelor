package org.example.university;

import org.example.utils.StudyProgram;

import java.util.Comparator;
import java.util.TreeSet;

public class Course<T extends Student> {
    private final static Comparator<Student> studentComparator = Comparator.comparing(Student::getName);
    private final String title;
    private final int maxCapacity;
    private final StudyProgram studyProgram;
    private TreeSet<T> students;

    public Course(String title, int maxCapacity, StudyProgram studyProgram) {
        this.title = title;
        this.maxCapacity = maxCapacity;
        this.studyProgram = studyProgram;
        students = new TreeSet<>(studentComparator);
    }

    /**
     * Add student to course students list return true if added successfully or false if else
     */
    protected boolean addStudent(T student) {
        if (getRemainingCapacity() > 0 || (student.getAverage() != null && minAverage() == student.getAverage())) {
            students.add(student);
            student.setCurs(this);
            return true;
        }
        return false;
    }

    /**
     * Return minimum average from students list or 0 if list is empty
     */
    protected double minAverage() {
        double minAverage = Double.MAX_VALUE;
        for (Student student : students) {
            if (student.getAverage() != null && student.getAverage() < minAverage) {
                minAverage = student.getAverage();
            }
        }
        return minAverage != Double.MAX_VALUE ? minAverage : 0;
    }

    /**
     * Get the remaining capacity
     */
    public int getRemainingCapacity() {
        return Math.max(getMaxCapacity() - students.size(), 0);
    }

    public StudyProgram getStudyProgram() {
        return studyProgram;
    }

    public String getTitle() {
        return title;
    }

    public int getMaxCapacity() {
        return maxCapacity;
    }

    public TreeSet<T> getStudents() {
        return students;
    }

    @Override
    public String toString() {
        StringBuilder course = new StringBuilder(("***" + System.lineSeparator() + title + " (" + maxCapacity + ")" + System.lineSeparator()));
        for (Student student : students) {
            course.append(student.getName()).append(" - ").append(student.getAverage()).append(System.lineSeparator());
        }
        return course.substring(0, course.length() - System.lineSeparator().length());
    }
}
