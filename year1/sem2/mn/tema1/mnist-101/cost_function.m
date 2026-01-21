function [J, grad] = cost_function(params, X, y, lambda, ...
                   input_layer_size, hidden_layer_size, ...
                   output_layer_size)
  % get Theta1 and Theta2 (from params)
  s1 = input_layer_size;
  s2 = hidden_layer_size;
  s3 = output_layer_size;
  [length col] = size(params);
  Theta1 = reshape(params(1:s2*(s1+1)), s2, s1 + 1);
  Theta2 = reshape(params(s2*(s1+1)+1:length), s3, s2 + 1);
  [m n] = size(X);

  % Forward propagation
  a1 = [ones(m, 1) X];
  z2 = Theta1 * a1';
  a2 = [ones(1, m); sigmoid(z2)];
  z3 = Theta2 * a2;
  a3 = sigmoid(z3);
  % make matrix Y with 10 colons and same lines as y
  % initialize it with zeros and 1 on positon as value of element from y
  Y = (eye(10)(y,:));

  % Cost function implementation
  termen1 = sum(sum((-Y' .* log(a3) - (1 - Y') .* log(1 - a3))));
  termen1 /= m;
  termen2 = (sum(sum(Theta1(:,2:end).^2)) + sum(sum(Theta2(:,2:end).^2))) * lambda / (2 * m);
  J = termen1 + termen2;

  % BackPropagation
  dero3 = a3 - Y';
  delta2 = dero3 * a2';
  dero2 = (Theta2(:,2:end)' * dero3) .* sigmoid(z2) .* (1 - sigmoid(z2));
  delta1 = dero2 * a1;

  % Determine the gradients
  grad1 = delta1 / m;
  grad2 = delta2 / m;
  grad1(:, 2:end) += (lambda / m) * Theta1(:, 2:end);
  grad2(:, 2:end) += (lambda / m) * Theta2(:, 2:end);

  % Final grad
  grad = [grad1(:); grad2(:)];
endfunction

