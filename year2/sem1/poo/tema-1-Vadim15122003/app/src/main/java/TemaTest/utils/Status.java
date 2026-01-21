package TemaTest.utils;

public enum Status {
    Ok("ok"),
    Err("error");
    private String string;

    Status(String string) {
        this.string = string;
    }

    @Override
    public String toString() {
        return string;
    }
}
