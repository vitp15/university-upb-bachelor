package org.example.university.students;

import org.example.university.Student;

public class LicenceStudent extends Student {
    public LicenceStudent(String name) {
        super(name);
    }

    @Override
    public String toString() {
        return "***" + System.lineSeparator() + "Student Licenta: " + super.getName() +
                (super.getAverage() != null ? (" - " + super.getAverage()) : "") +
                (super.getCurs().getTitle() != null ? (" - " + super.getCurs().getTitle()) : "");
    }
}
