function [FeatureMatrix] = prepare_for_regression(InitialMatrix)
  % get matrix size
  [m n] = size(InitialMatrix);
  for i = 1:m
    col_in_plus = 0;
    for k = 1:n
      j = k + col_in_plus;
      % if yes place value 1 if no 0
      if strcmp(InitialMatrix{i, j - col_in_plus}, "yes")
        FeatureMatrix(i, j) = 1;
      elseif strcmp(InitialMatrix{i, j - col_in_plus}, "no")
        FeatureMatrix(i, j) = 0;
      % if one of this 3 options we need one colod in plus
      elseif strcmp(InitialMatrix{i, j - col_in_plus}, "semi-furnished")
        FeatureMatrix(i, j) = 1;
        FeatureMatrix(i, j + 1) = 0;
        col_in_plus++;
      elseif strcmp(InitialMatrix{i, j - col_in_plus}, "unfurnished")
        FeatureMatrix(i, j) = 0;
        FeatureMatrix(i, j + 1) = 1;
        col_in_plus++;
      elseif strcmp(InitialMatrix{i, j - col_in_plus}, "furnished")
        FeatureMatrix(i, j) = 0;
        FeatureMatrix(i, j + 1) = 0;
        col_in_plus++;
      % if is number transform string in their number value
      elseif ~isnan(str2num(InitialMatrix{i, j - col_in_plus}))
        FeatureMatrix(i, j) = str2num(InitialMatrix{i, j - col_in_plus});
      endif
    endfor
  endfor
endfunction

