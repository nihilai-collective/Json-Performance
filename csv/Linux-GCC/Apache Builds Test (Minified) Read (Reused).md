
----
### Apache Builds Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3070.68 | 0.0320736 | 4925.33ms | 94653 | 2560 | 227581 | 29396.8 | 0.110546 | 1.63547 | 8.37531 | 1.48978 | 0.00445995 | 6.94147e-06 | 3.50788e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 1994.74 | 0.0166038 | 6569.21ms | 94653 | 4890 | 276070 | 45253 | 0.14715 | 2.52774 | 12.3513 | 2.00955 | 0.00878394 | 2.33357e-05 | 1.89174e-05 | 2(Loss) | true |
| Glaze | 1990.49 | 0.0962905 | 6540.24ms | 94653 | 4890 | 9.32452e+06 | 45349.8 | 0.341837 | 2.51519 | 11.7749 | 2.23988 | 0.00933778 | 1.06232e-05 | 5.6627e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1962.21 | 0.0203097 | 6594.09ms | 94653 | 4890 | 426871 | 46003.4 | 0.168822 | 2.55341 | 10.6417 | 2.02188 | 0.00734208 | 8.77816e-06 | 4.85899e-06 | 4(Loss) | true |
| simdjson (reflection) | 1796.7 | 0.0264942 | 7035.98ms | 94653 | 2560 | 453586 | 50241.1 | 0.0465723 | 2.79048 | 11.1331 | 1.89915 | 0.00402277 | 9.60333e-06 | 5.63737e-06 | 5(Loss) | true |
