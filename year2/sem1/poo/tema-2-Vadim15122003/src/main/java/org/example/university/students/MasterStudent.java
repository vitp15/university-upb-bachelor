package org.example.university.students;

import org.example.university.Student;

public class MasterStudent extends Student {
    public MasterStudent(String name) {
        super(name);
    }

    @Override
    public String toString() {
        return "***" + System.lineSeparator() + "Student Master: " + super.getName() +
                (super.getAverage() != null ? (" - " + super.getAverage()) : "") +
                (super.getCurs().getTitle() != null ? (" - " + super.getCurs().getTitle()) : "");
    }
}
