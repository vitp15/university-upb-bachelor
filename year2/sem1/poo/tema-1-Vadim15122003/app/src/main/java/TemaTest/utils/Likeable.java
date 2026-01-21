package TemaTest.utils;

public interface Likeable {
    boolean like(String username);

    boolean unlike(String username);

    int likesNumber();

    int getElementId();
}
