package TemaTest;

import TemaTest.utils.Status;

import java.util.Comparator;
import java.util.Iterator;
import java.util.LinkedList;
import java.util.List;

public class Utils {

    /**
     * Print message like in json format
     */
    public static void printActionMessage(Status status, String message) {
        System.out.println("{'status' : '" + status + "', 'message' : " + (message.replace(" ", "").startsWith("[") ? "" : "'") + message + (message.replace(" ", "").endsWith("]") ? "" : "'") + "}");
    }

    /**
     * Get value of param starting from start from string to string length - 1
     */
    public static String getParamValue(String string, int start) {
        return string.substring(start, string.length() - 1);
    }

    /**
     * Return a list like json format with a list details
     */
    public static <T> String listDetails(LinkedList<T> list, List<String> moreDetails, boolean space_at_end) {
        String message = "[";
        Iterator<String> iterator = null;
        if (moreDetails != null) {
            iterator = moreDetails.iterator();
        }
        for (T item : list) {
            message += ("{" + item + (iterator != null ? iterator.next() : "") + "},");
        }
        message = message.substring(0, message.length() - 1);
        message += ((space_at_end ? " " : "") + "]");
        return message;
    }

    /**
     * Sort a list with comparator and then return a list like json format with a list details
     */
    public static <T> String listDetails(LinkedList<T> list, List<String> moreDetails, Comparator<T> comparator, boolean space_at_end) {
        list.sort(comparator);
        return listDetails(list, moreDetails, space_at_end);
    }

    /**
     * Return a list with persons in json format
     */
    public static String personList(LinkedList<Utiliztor> list) {
        String message = "[";
        for (Utiliztor following : list) {
            message += ("'" + following.getUsername() + "',");
        }
        message = message.substring(0, message.length() - 1);
        message += "]";
        return message;
    }
}
