package org.poo.cb.bank.commands;

import org.poo.cb.bank.EBanca;
import org.poo.cb.exceptions.MyException;

public class CommandFactory {
    public Command getCommand(String command) {
        String[] elements = command.split(" ");
        try {
            if (command.startsWith("CREATE USER ")) {
                return new CreateUser(elements[2], elements[3], elements[4], command.substring(command.indexOf(elements[5])));
            } else if (command.startsWith("ADD FRIEND ")) {
                return new AddFriend(elements[2], elements[3]);
            } else if (command.startsWith("ADD ACCOUNT ")) {
                return new AddAccount(elements[2], elements[3]);
            } else if (command.startsWith("ADD MONEY ")) {
                return new AddMoney(elements[2], elements[3], Double.parseDouble(elements[4]));
            } else if (command.startsWith("EXCHANGE MONEY ")) {
                return new ExchangeMoney(elements[2], elements[3], elements[4], Double.parseDouble(elements[5]));
            } else if (command.startsWith("TRANSFER MONEY ")) {
                return new TransferMoney(elements[2], elements[3], elements[4], Double.parseDouble(elements[5]));
            } else if (command.startsWith("BUY STOCKS ")) {
                return new BuyStocks(elements[2], elements[3], Double.parseDouble(elements[4]));
            } else if (command.startsWith("RECOMMEND STOCKS")) {
                return new RecommendStocks();
            } else if (command.startsWith("LIST USER ")) {
                return new ListUser(elements[2]);
            } else if (command.startsWith("LIST PORTFOLIO ")) {
                return new ListPortfolio(elements[2]);
            } else if (command.startsWith("BUY PREMIUM ")) {
                return new BuyPremium(elements[2]);
            }
        } catch (NumberFormatException e) {
            System.out.println(e.getMessage());
        }
        return null;
    }

    class CreateUser implements Command {
        private final String email;
        private final String firstName;
        private final String lastName;
        private final String address;

        public CreateUser(String email, String firstName, String lastName, String address) {
            this.email = email;
            this.firstName = firstName;
            this.lastName = lastName;
            this.address = address;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.createUser(email, firstName, lastName, address);
        }
    }

    class AddFriend implements Command {
        private final String emailUser;
        private final String emailFriend;

        public AddFriend(String emailUser, String emailFriend) {
            this.emailUser = emailUser;
            this.emailFriend = emailFriend;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.addFriend(emailUser, emailFriend);
        }
    }

    class AddAccount implements Command {
        private final String email;
        private final String currency;

        public AddAccount(String email, String currency) {
            this.email = email;
            this.currency = currency;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.addAccount(email, currency);
        }
    }

    class AddMoney implements Command {
        private final String email;
        private final String currency;
        private final Double ammount;

        public AddMoney(String email, String currency, Double amount) {
            this.email = email;
            this.currency = currency;
            this.ammount = amount;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.addMoney(email, currency, ammount);
        }
    }

    class ExchangeMoney implements Command {
        private final String email;
        private final String sourceCurrency;
        private final String destinationCurrency;
        private final Double ammount;

        public ExchangeMoney(String email, String sourceCurrency, String destinationCurrency, Double ammount) {
            this.email = email;
            this.sourceCurrency = sourceCurrency;
            this.destinationCurrency = destinationCurrency;
            this.ammount = ammount;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.exchangeMoney(email, sourceCurrency, destinationCurrency, ammount);
        }
    }

    class TransferMoney implements Command {
        private final String email;
        private final String friendEmail;
        private final String currency;
        private final Double ammount;

        public TransferMoney(String email, String friendEmail, String currency, Double ammount) {
            this.email = email;
            this.friendEmail = friendEmail;
            this.currency = currency;
            this.ammount = ammount;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.transferMoney(email, friendEmail, currency, ammount);
        }
    }

    class BuyStocks implements Command {
        private final String email;
        private final String company;
        private final Double amount;

        public BuyStocks(String email, String company, Double amount) {
            this.email = email;
            this.company = company;
            this.amount = amount;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.buyStocks(email, company, amount);
        }
    }

    class RecommendStocks implements Command {
        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.recommendStocks();
        }
    }

    class ListUser implements Command {
        private final String email;

        public ListUser(String email) {
            this.email = email;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.listUser(email);
        }
    }

    class ListPortfolio implements Command {
        private final String email;

        public ListPortfolio(String email) {
            this.email = email;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.listPortfolio(email);
        }
    }

    class BuyPremium implements Command {
        private final String email;

        public BuyPremium(String email) {
            this.email = email;
        }

        @Override
        public void execute(EBanca eBanca) throws MyException {
            eBanca.buyPremium(email);
        }
    }
}
