# EBanca
### In this project i implemented a banck
### For this i used 5 Design Patterns
- Singleton
- Decorator
- Strategy
- Command
- Factory

> The main class that make all actions is Ebanca. This is a class that implements **Singleton** pattern.
> Because it is only one bank Ebanca and when I use them I use the single instance to it.
> In this class I has 3 HasMaps where I store data. One for all users. One for all available
> currencies and one for all available actions.
> 

> User is implemented with **Decorator** pattern. I had an interface User with all actions that a user can do.
> Then CommonUser implements this interface and define all actions for a common user. UserDecorator class also implements
> User interface and has an instance to a user that they decorate. (All functions in this class basic are user.function()).
> PremiumUser extends UserDecorator, and they have some new features that a common user don't have. (no more commission for exchange 
> and 5% discount for recommended stocks by Ebanca). If in future we will want to decorate users in another method 
> (Vip User with another benefits than Premium etc.) We can make a class for this and use them.
> CommonUser store all data about user and also has a portfolio that is implemented with Portfolio class
> 

> In Portfolio class I have 2 LinkedHashMap with accounts and all actions that a user has. Account is a class that has a MyCurrency in them 
> and amount of this currency. MyAction is a class that has an Action instance and amount of this action that users had.
> 

> To determine that actions to recommend we use **Strategy** pattern. We have a Context class that we can create with a specific Strategy 
> And they will execute with this Strategy. We have a Strategy Interface with a function that return all recommended stocks. 
> And SMAStrategy class that implements this function with SMA strategy. If in future we will want to use another Strategy in context 
> we can easily make it by creating a new class that implements a new strategy and then to use it.
>

> To execute commands by our bank we use **Command** pattern. We have a Command interface with a method execute that has an Ebanca instance as parameter.
> In CommandExecuter class I have a list with commands that first I read in main, and then I execute all of them in a loop.
> For Commands, I use **Factory** pattern depending on what command I read from file I make an instance of corresponding class 
> (that implements Command, all these classes are intern classes of CommandFactory class). In this way I read and execute commands with Ebanca.
>

> For errors, I create a folder (exceptions) with all personalized Exceptions that I use in this project
> 

> Actions that can be executed by Ebanca are:
> - Create a new user
> - Add friends
> - Add account
> - Add money
> - Exchange money
> - Transfer money
> - But stocks
> - Recommend stocks
> - List user
> - List portfolio
> - Buy premium
>
> All these functions are implemented corresponding with the requirements of the project
>
