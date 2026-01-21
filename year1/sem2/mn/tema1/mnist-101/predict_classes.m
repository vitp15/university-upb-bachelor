function [classes] = predict_classes(X, weights, ...
                  input_layer_size, hidden_layer_size, ...
                  output_layer_size)
  % get Theta1 and Theta2 (from weights).
  s1 = input_layer_size;
  s2 = hidden_layer_size;
  s3 = output_layer_size;
  [length col] = size(weights);
  Theta1 = reshape(weights(1:s2*(s1+1)), s2, s1 + 1);
  Theta2 = reshape(weights(s2*(s1+1)+1:length), s3, s2 + 1);
  [m n] = size(X);

  % Forward propagation
  a1 = [ones(m, 1) X];
  z2 = Theta1 * a1';
  a2 = [ones(1, m); sigmoid(z2)];
  z3 = Theta2 * a2;
  a3 = sigmoid(z3);

  % get predicted numbers
  [max_values indices] = max(a3);
  classes = indices';
endfunction

