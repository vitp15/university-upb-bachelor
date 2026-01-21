package org.example.university;

import java.util.LinkedList;

public class Student {
    private final String name;
    private Course curs;
    private Double average;
    private LinkedList<Course<Student>> preferences;

    public Student(String name) {
        this.name = name;
        preferences = new LinkedList<>();
    }

    /**
     * Add a course preference to student preference queue
     */
    protected void addPreference(Course<Student> course) {
        preferences.add(course);
    }

    /**
     * Return next preferred course from student preference list
     */
    protected Course<Student> getNextPrefered() {
        if (!preferences.isEmpty()) {
            return preferences.pop();
        } else {
            return null;
        }
    }

    protected void setCurs(Course curs) {
        this.curs = curs;
    }

    protected void setAverage(Double average) {
        this.average = average;
    }

    public String getName() {
        return name;
    }

    public Course getCurs() {
        return curs;
    }

    public Double getAverage() {
        return average;
    }
}
