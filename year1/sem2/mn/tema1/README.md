Markov is coming
  At the start we get Labyrynth matrix from file, then get adjacency and link matrix
  from this Labyrynth matrix. Then we get jacobi parameters and perform Jacobi metod to
  get vector of probabiliteis, with this vector then we found a path to win in our
	labyrynth

parse_labyrynt:
  this function return a matrix Labyrynth from file given as argument
get_adjacency_matrix:
  this function return adjaceny matrix from Labyrynth matrix from previous function
get_link_matrix:
  this function return link matrix from Labyrynth matrix from parse_labyrynth function
get_Jacobi_parameters:
  this function return matrix and vector for iteration from link matrix
perform_iterative:
  this function perform Jacobi method
heuristic_greedy:
  this function gain a start position vector of propabilities and adjaceny matrix
  and return a vector path with position from start to win
decode_path:
  this function gain a path vector and return a matrix with 2 colons that contains
  position of line and column of celula in initial matrix


Linear Regression
	At the start we get our InitialMatrix and a colomn vector Y from a file. after that
	we get FetureMatrix (replace strings in InitialMatrix with values of 0 and 1) and then
	we need to get Theta (colomn vector) and with them to calculate our cost function

parse_data_set_file:
  this function get a path to text file and return from them an InitialMatrix and a
  vector Y
prepare_for_regression:
  this function transform strings from InitialMatrix into corect values of 0 and 1
linear_regression_cost_function:
  This function get a colon vector Theta, FeatureMatrix and a colomn vector Y (outputs)
  and perform cost function
parse_csv_file:
  this function get a csv file and return from them an InitialMatrix and a
  vector Y
gradient_descent:
	This function determinate Theta using gradient descendent method described in
	requiments
normal_equation:
	This function determinate Theta using conjugat gradient method described in
	requiments
lasso_regression_cost_function:
	This function get a colon vector Theta, FeatureMatrix, a colomn vector Y (outputs)
  and lambda (regularization) and perform rigide regresion cost function


MNIST
	Here first we load data (vector y with initial numbers and matrix X with image data
	400 pixels (images are 20x20)) after that we shuffle lines of matrix X and vector y
	and slipt them into train and tests, after that we initialize weights with that we can
	perform cost function. with functions predict classes we can to predict our numbers
	from images

load_dataset:
	this function load data and return matrix X and vector y
split_dataset:
	this function get matrix X , vector y and a procent value, they shuffle lines of X
	and y and then firt lines as precent are returned as train and rest as test
initialize_weights:
	this function ghet a prev and next value and return a matrix with random values
	bewteen -epsilon and epsilon
cost_function:
	this function get a vector params, matrix X, vector y, input_layer_size,
	hidden_layer_size and output_layer_size. First we get Theta1 and Theta2 from params
	vector then we perform forwardpropagation after we calculate J and perform
	backpropagation and determinate dradients, return J and gradients
predict_classes:
	this function get a vector weights, matrix X, input_layer_size,
	hidden_layer_size and output_layer_size. We get Theta1 and Theta2 and perform
	forwardpropagation to get a3 and from this matrix we can get predictions (biggest
	value from colomn) and return a vector of predictions (classes)

Resourses:
	https://docs.octave.org/v4.2.2/
	https://en.wikipedia.org/wiki/Backpropagation
	https://en.m.wikipedia.org/wiki/One-hot

120 pct on local checker
