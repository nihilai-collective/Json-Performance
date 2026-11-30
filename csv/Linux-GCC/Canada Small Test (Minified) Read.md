
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 894.827 | 0.0766 | 499.105ms | 4630 | 80 | 1142.96 | 4934.49 | 0.000253318 | 2.75131 | 1(Win) | true |
| Jsonifier (two-stage) | 788.676 | 0.159008 | 577.65ms | 4630 | 2560 | 202882 | 5598.64 | 0.839465 | 3.1231 | 2(Loss) | true |
| simdjson (reflection) | 676.37 | 0.0729925 | 675.14ms | 4630 | 80 | 1816.52 | 6528.25 | 0.0820187 | 3.64497 | 3(Loss) | true |
| Glaze | 670.56 | 0.180983 | 661.818ms | 4630 | 2560 | 363584 | 6584.81 | 0.0813652 | 3.67641 | 4(Loss) | true |
| simdjson (ondemand) | 650.782 | 0.304305 | 693.042ms | 4630 | 640 | 272828 | 6784.94 | 0.0722127 | 3.78834 | 5(Loss) | true |
