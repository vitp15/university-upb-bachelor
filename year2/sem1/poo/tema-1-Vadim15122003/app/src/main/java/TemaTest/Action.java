package TemaTest;

import TemaTest.utils.Likeable;
import TemaTest.utils.Status;

import java.util.LinkedList;

import static TemaTest.Utils.*;

public class Action {

    /**
     * Verify if user credentials are valid
     */
    public static boolean isLogin(String[] strings) {
        if (strings.length <= 2 || !strings[1].startsWith("-u") || !strings[2].startsWith("-p")) {
            printActionMessage(Status.Err, "You need to be authenticated");
        } else {
            Database.loadUsers();
            if (!Utiliztor.exist(getParamValue(strings[1], 4), getParamValue(strings[2], 4))) {
                printActionMessage(Status.Err, "Login failed");
            } else {
                return true;
            }
        }
        return false;
    }

    /**
     * Create a user by given username and password
     * if they don't exit already
     */
    public static void createUser(String[] strings) {
        if (strings.length < 2 || !strings[1].startsWith("-u")) {
            printActionMessage(Status.Err, "Please provide username");
        } else if (strings.length < 3 || !strings[2].startsWith("-p")) {
            printActionMessage(Status.Err, "Please provide password");
        } else {
            Database.loadUsers();
            if (Utiliztor.getUser(strings[1].substring(4, strings[1].length() - 1)) != null) {
                printActionMessage(Status.Err, "User already exists");
            } else {
                Database.append(Database.USERS, new Utiliztor(getParamValue(strings[1], 4),
                        getParamValue(strings[2], 4)).databseString());
                printActionMessage(Status.Ok, "User created successfully");
            }
        }
    }

    /**
     * Create a post
     */
    public static void createPost(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-text")) {
            printActionMessage(Status.Err, "No text provided");
        } else if (strings[3].length() > 308) {
            printActionMessage(Status.Err, "Post text length exceeded");
        } else {
            Database.loadPosts();
            Postare post = new Postare(user.getUsername(), getParamValue(strings[3], 7));
            Database.append(Database.POSTS, post.databseString());
            printActionMessage(Status.Ok, "Post added successfully");
        }
    }

    /**
     * Delete post if they are of current user
     */
    public static void deletePost(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-id")) {
            printActionMessage(Status.Err, "No identifier was provided");
        } else {
            Database.loadPosts();
            Postare post = user.getPost(Integer.parseInt(getParamValue(strings[3], 5)));
            if (post == null) {
                printActionMessage(Status.Err, "The identifier was not valid");
            } else {
                deletePost(post);
                printActionMessage(Status.Ok, "Post deleted successfully");
            }
        }
    }

    /**
     * Delete post "post"
     */
    private static void deletePost(Postare post) {
        Database.remmove(Database.POSTS, String.valueOf(post.getId()));
        for (Utiliztor user : post.getLikesUsers()) {
            if (post.unlike(user.getUsername())) {
                Database.remmove(Database.LIKES, "post" + "," + post.getId() + "," + user.getUsername());
            }
        }
        for (Comentariu comment : post.getComments()) {
            deleteComment(comment);
        }
        post.deletePost();
    }

    /**
     * Follow user given by username
     */
    public static void followUser(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-username")) {
            printActionMessage(Status.Err, "No username to follow was provided");
        } else {
            Database.loadFollows();
            Utiliztor user1 = Utiliztor.getUser(getParamValue(strings[3], 11));
            if (user1 == null) {
                printActionMessage(Status.Err, "The username to follow was not valid");
            } else if (user.follow(user1.getUsername())) {
                Database.append(Database.FOLLOWS, user.getUsername() + "," + user1.getUsername());
                printActionMessage(Status.Ok, "Operation executed successfully");
            } else {
                printActionMessage(Status.Err, "The username to follow was not valid");
            }
        }
    }

    /**
     * Unfollow user if they aren't unfollowed already
     */
    public static void unfollowUser(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-username")) {
            printActionMessage(Status.Err, "No username to unfollow was provided");
        } else {
            Database.loadFollows();
            Utiliztor user1 = Utiliztor.getUser(getParamValue(strings[3], 11));
            if (user1 == null) {
                printActionMessage(Status.Err, "The username to unfollow was not valid");
            } else if (user.unfollow(user1.getUsername())) {
                Database.remmove(Database.FOLLOWS, user.getUsername() + "," + user1.getUsername());
                printActionMessage(Status.Ok, "Operation executed successfully");
            } else {
                printActionMessage(Status.Err, "The username to unfollow was not valid");
            }
        }
    }

    /**
     * Like likeable object by user
     */
    private static void like(Utiliztor user, Likeable likeable) {
        if (likeable.like(user.getUsername())) {
            Database.append(Database.LIKES, (likeable instanceof Postare ? "post" : "comment") + "," + likeable.getElementId() + "," + user.getUsername());
            printActionMessage(Status.Ok, "Operation executed successfully");
        } else {
            printActionMessage(Status.Err, "The " + (likeable instanceof Postare ? "post" : "comment") + " identifier to like was not valid");
        }
    }

    /**
     * Unlike likeable object by user
     */
    private static void unlike(Utiliztor user, Likeable likeable) {
        if (likeable.unlike(user.getUsername())) {
            Database.remmove(Database.LIKES, (likeable instanceof Postare ? "post" : "comment") + "," + likeable.getElementId() + "," + user.getUsername());
            printActionMessage(Status.Ok, "Operation executed successfully");
        } else {
            printActionMessage(Status.Err, "The " + (likeable instanceof Postare ? "post" : "comment") + " identifier to unlike was not valid");
        }
    }

    /**
     * Like post (if they aren't created by user)
     */
    public static void likePost(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-post-id")) {
            printActionMessage(Status.Err, "No post identifier to like was provided");
        } else {
            Database.loadPosts();
            Database.loadLikes();
            Postare post = Postare.getPost(Integer.parseInt(getParamValue(strings[3], 10)));
            if (post == null || post.getUser() == user) {
                printActionMessage(Status.Err, "The post identifier to like was not valid");
            } else {
                like(user, post);
            }
        }
    }

    /**
     * Unlike post if they aren't unliked already
     */
    public static void unlikePost(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-post-id")) {
            printActionMessage(Status.Err, "No post identifier to unlike was provided");
        } else {
            Database.loadPosts();
            Database.loadLikes();
            Postare post = Postare.getPost(Integer.parseInt(getParamValue(strings[3], 10)));
            if (post == null) {
                printActionMessage(Status.Err, "The post identifier to unlike was not valid");
            } else {
                unlike(user, post);
            }
        }
    }

    /**
     * Like a comment if they aren't written by user
     */
    public static void likeComment(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-comment-id")) {
            printActionMessage(Status.Err, "No comment identifier to like was provided");
        } else {
            Database.loadPosts();
            Database.loadComments();
            Database.loadLikes();
            Comentariu comment = Comentariu.getComment(Integer.parseInt(getParamValue(strings[3], 13)));
            if (comment == null || comment.getUser() == user) {
                printActionMessage(Status.Err, "The comment identifier to like was not valid");
            } else {
                like(user, comment);
            }
        }
    }

    /**
     * Unlike a comment if user liked them
     */
    public static void unlikeComment(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-comment-id")) {
            printActionMessage(Status.Err, "No comment identifier to unlike was provided");
        } else {
            Database.loadPosts();
            Database.loadComments();
            Database.loadLikes();
            Comentariu comment = Comentariu.getComment(Integer.parseInt(getParamValue(strings[3], 13)));
            if (comment == null) {
                printActionMessage(Status.Err, "The comment identifier to unlike was not valid");
            } else {
                unlike(user, comment);
            }
        }
    }

    /**
     * Comment a post
     */
    public static void comment(Utiliztor user, String[] strings) {
        if (strings.length != 5 || !strings[4].startsWith("-text")) {
            printActionMessage(Status.Err, "No text provided");
        } else if (strings[4].length() > 308) {
            printActionMessage(Status.Err, "Comment text length exceeded");
        } else {
            Database.loadPosts();
            Database.loadComments();
            Comentariu comment = new Comentariu(user, getParamValue(strings[4], 7), Integer.parseInt(getParamValue(strings[3], 10)));
            Database.append(Database.COMMENTS, comment.databseString());
            printActionMessage(Status.Ok, "Comment added successfully");
        }
    }

    /**
     * Delete comment
     */
    public static void deleteComment(Utiliztor user, String[] strings) {
        if (strings.length != 4 || !strings[3].startsWith("-id")) {
            printActionMessage(Status.Err, "No identifier was provided");
        } else {
            Database.loadPosts();
            Database.loadComments();
            Comentariu comment = Comentariu.getComment(Integer.parseInt(getParamValue(strings[3], 5)));
            if (comment == null || (user.getPost(comment.getPost().getId()) == null && comment.getUser() != user)) {
                printActionMessage(Status.Err, "The identifier was not valid");
            } else {
                deleteComment(comment);
                printActionMessage(Status.Ok, "Operation executed successfully");
            }
        }
    }

    /**
     * Delete comment "comment"
     */
    private static void deleteComment(Comentariu comment) {
        Database.remmove(Database.COMMENTS, String.valueOf(comment.getId()));
        for (Utiliztor user : comment.getLikesUsers()) {
            if (comment.unlike(user.getUsername())) {
                Database.remmove(Database.LIKES, "comment" + "," + comment.getId() + "," + user.getUsername());
            }
        }
        comment.deleteComment();
    }

    /**
     * Print all post of followings users
     */
    public static void allFollowingsPosts(Utiliztor user) {
        Database.loadPosts();
        Database.loadFollows();
        LinkedList<Postare> posts = user.getAllFollowingsPosts();
        LinkedList<String> moreDetails = new LinkedList<>();
        for (Postare post : posts) {
            moreDetails.add(", 'username' : '" + post.getUser().getUsername() + "'");
        }
        printActionMessage(Status.Ok, Utils.<Postare>listDetails(posts, moreDetails, false));
    }

    /**
     * Print all posts of current user
     */
    public static void getPosts(Utiliztor user, String[] strings) {
        Database.loadPosts();
        Database.loadFollows();
        if (strings.length != 4 || !strings[3].startsWith("-username")) {
            printActionMessage(Status.Err, "No username to list posts was provided");
        } else {
            Utiliztor user1 = Utiliztor.getUser(getParamValue(strings[3], 11));
            if (user1 == null || !user.isFollowing(user1)) {
                printActionMessage(Status.Err, "The username to list posts was not valid");
            } else {
                printActionMessage(Status.Ok, Utils.listDetails(user1.getPosts(), null, Utiliztor.getPostsComparator(), false));
            }
        }
    }

    /**
     * Print details of post with id post_id
     */
    public static void getPostDetails(Utiliztor user, String[] strings) {
        Database.loadPosts();
        Database.loadComments();
        Database.loadFollows();
        Database.loadLikes();
        if (strings.length != 4 || !strings[3].startsWith("-post-id")) {
            printActionMessage(Status.Err, "No post identifier was provided");
        } else {
            Postare post = Postare.getPost(Integer.parseInt(getParamValue(strings[3], 10)));
            if (post == null || (!user.isFollowing(post.getUser()) && post.getUser() != user)) {
                printActionMessage(Status.Err, "The post identifier was not valid");
            } else {
                printActionMessage(Status.Ok, "[{ " + post.details() + " }] ");
            }
        }
    }

    /**
     * Print list of followings users by current user
     */
    public static void followingsList(Utiliztor user) {
        Database.loadFollows();
        printActionMessage(Status.Ok, personList(user.getFollowings()));
    }

    public static void followersList(String[] strings) {
        Database.loadFollows();
        if (strings.length != 4 || !strings[3].startsWith("-username")) {
            printActionMessage(Status.Err, "No username to list followers was provided");
        } else {
            Utiliztor user1 = Utiliztor.getUser(getParamValue(strings[3], 11));
            if (user1 == null) {
                printActionMessage(Status.Err, "The username to list followers was not valid");
            } else {
                printActionMessage(Status.Ok, personList(user1.getFollowers()));
            }
        }
    }

    /**
     * Print top nr of most liked posts
     */
    public static void mostLikedPosts(int nr) {
        Database.loadPosts();
        Database.loadLikes();
        LinkedList<Postare> posts = Postare.topLiked(nr);
        LinkedList<String> moreDetails = new LinkedList<>();
        for (Postare post : posts) {
            moreDetails.add(", 'username' : '" + post.getUser().getUsername() + "'" +
                    ", 'number_of_likes' : '" + post.likesNumber() + "'");
        }
        printActionMessage(Status.Ok, Utils.listDetails(posts, moreDetails, true));
    }

    /**
     * Print top nr of most commented posts
     */
    public static void mostCommentedPosts(int nr) {
        Database.loadPosts();
        Database.loadComments();
        LinkedList<Postare> posts = Postare.topCommented(nr);
        LinkedList<String> moreDetails = new LinkedList<>();
        for (Postare post : posts) {
            moreDetails.add(", 'username' : '" + post.getUser().getUsername() + "'" +
                    ", 'number_of_comments' : '" + post.commentsNumber() + "'");
        }
        printActionMessage(Status.Ok, Utils.listDetails(posts, moreDetails, false));
    }

    /**
     * Print top nr of most followed users
     */
    public static void mostFollowedUsers(int nr) {
        Database.loadFollows();
        LinkedList<Utiliztor> users = Utiliztor.topFollowed(nr);
        LinkedList<String> moreDetails = new LinkedList<>();
        for (Utiliztor user : users) {
            moreDetails.add(", 'number_of_followers' : '" + user.followersNr() + "'");
        }
        printActionMessage(Status.Ok, Utils.listDetails(users, moreDetails, true));
    }

    /**
     * Print top nr of most liked users (posts + comments)
     */
    public static void mostLikedUsers(int nr) {
        Database.loadPosts();
        Database.loadComments();
        Database.loadLikes();
        LinkedList<Utiliztor> users = Utiliztor.topLiked(nr);
        LinkedList<String> moreDetails = new LinkedList<>();
        for (Utiliztor user : users) {
            moreDetails.add(", 'number_of_likes' : '" + user.likesNr() + "'");
        }
        printActionMessage(Status.Ok, Utils.listDetails(users, moreDetails, false));
    }
}
