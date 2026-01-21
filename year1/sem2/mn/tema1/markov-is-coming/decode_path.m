function [decoded_path] = decode_path(path, lines, cols)
  [n n] = size(path);
  % fill matrix decode wich zeros
  decoded_path = zeros(n-1, 2);
  for i=1:n-1
    % set corect positions of path(i) in matrix
    if mod(path(i), cols) != 0
      decoded_path(i, 2) = mod(path(i), cols);
      decoded_path(i, 1) = floor(path(i) / cols + 1);
    else
      decoded_path(i, 2) = cols;
      decoded_path(i, 1) = floor(path(i) / cols);
    endif
  endfor
endfunction

