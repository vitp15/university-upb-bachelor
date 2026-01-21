package TemaTest;

import TemaTest.utils.Status;

import static TemaTest.Action.*;

public class App {

    public App() {

    }

    /**
     * Manage all incoming commands
     */
    public static void main(String[] strings) {
        if (strings == null || strings.length == 0) {
            System.out.print("Hello world!");
        } else if (strings[0].equals("-cleanup-all")) {
            Database.cleanALL();
            Utils.printActionMessage(Status.Ok, "Cleanup finished successfully");
        } else if (strings[0].equals("-create-user")) {
            createUser(strings);
        } else if (isLogin(strings)) {
            Utiliztor user = Utiliztor.getUser(strings[1].substring(4, strings[1].length() - 1));
            if (strings[0].equals("-create-post")) {
                createPost(user, strings);
            } else if (strings[0].equals("-delete-post-by-id")) {
                deletePost(user, strings);
            } else if (strings[0].equals("-follow-user-by-username")) {
                followUser(user, strings);
            } else if (strings[0].equals("-unfollow-user-by-username")) {
                unfollowUser(user, strings);
            } else if (strings[0].equals("-like-post")) {
                likePost(user, strings);
            } else if (strings[0].equals("-unlike-post")) {
                unlikePost(user, strings);
            } else if (strings[0].equals("-like-comment")) {
                likeComment(user, strings);
            } else if (strings[0].equals("-unlike-comment")) {
                unlikeComment(user, strings);
            } else if (strings[0].equals("-get-followings-posts")) {
                allFollowingsPosts(user);
            } else if (strings[0].equals("-get-user-posts")) {
                getPosts(user, strings);
            } else if (strings[0].equals("-get-post-details")) {
                getPostDetails(user, strings);
            } else if (strings[0].equals("-comment-post")) {
                comment(user, strings);
            } else if (strings[0].equals("-delete-comment-by-id")) {
                deleteComment(user, strings);
            } else if (strings[0].equals("-get-following")) {
                followingsList(user);
            } else if (strings[0].equals("-get-followers")) {
                followersList(strings);
            } else if (strings[0].equals("-get-most-liked-posts")) {
                mostLikedPosts(5);
            } else if (strings[0].equals("-get-most-commented-posts")) {
                mostCommentedPosts(5);
            } else if (strings[0].equals("-get-most-followed-users")) {
                mostFollowedUsers(5);
            } else if (strings[0].equals("-get-most-liked-users")) {
                mostLikedUsers(5);
            }
        }
    }
}
