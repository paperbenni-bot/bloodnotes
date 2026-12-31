#set page(width: 595pt, height: 842pt, margin: 56pt)
#set text(size: 10.5pt, font: "New Computer Modern")
#show heading: set text(fill: rgb("#2b3a67"))
= Lecture 04: Neural Networks

#text(size: 9pt, fill: rgb("#6b7280"))[Foundations of Machine Learning · Autumn term]

== 1. Linear models

A linear model predicts $hat(y) = w^top x + b$. Stacking many such units with a
non-linear activation gives a network:

$ h^((1)) = sigma(W^((1)) x + b^((1))), quad h^((2)) = sigma(W^((2)) h^((1)) + b^((2))) $

The activation $sigma$ is applied elementwise. Common choices are the logistic
sigmoid, $tanh$, and the rectified linear unit $"ReLU"(z) = max(0, z)$.

== 2. Loss and gradients

For a dataset ${(x_i, y_i)}$ the empirical risk is

$ L(W) = 1/N sum_(i=1)^N ell(f(x_i; W), y_i) + lambda / 2 ||W||_F^2 $

Gradients flow backwards through the chain rule:

$ (partial L)/(partial W^((l))) = delta^((l)) (h^((l-1)))^top, quad delta^((l)) = (W^((l+1)))^top delta^((l+1)) dot.o sigma'(z^((l))) $

== 3. Optimisation

#table(columns: (1fr, 1fr), stroke: 0.5pt + rgb("#c7cbd8"),
  table.header([*Method*], [*Update rule*]),
  [SGD], [$theta <- theta - eta nabla L(theta)$],
  [Momentum], [$v <- beta v + nabla L(theta); quad theta <- theta - eta v$],
  [Adam], [$m_t, v_t$ running averages, bias corrected],
)

== 4. Regularisation

- Dropout: randomly zero activations with probability $p$ during training.
- Weight decay: add $lambda ||W||^2$ to the loss.
- Early stopping: monitor validation loss and stop when it rises.

#v(10pt)
#text(fill: rgb("#9aa0ad"), size: 9pt)[Key idea: depth gives compositionality; gradients make it trainable.]
