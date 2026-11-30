
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1866.49 | 0.0785642 | 8538.61ms | 5373214 | 160 | 7.44367e+08 | 2.74542e+06 | 0.232526 | 2.6737 | 14.475 | 2.96955 | 0.00325427 | 0.0383283 | 0.000607785 | 1(Win) | true |
| Jsonifier (two-stage) | 1842.59 | 0.16741 | 8634ms | 5373214 | 30 | 6.50268e+08 | 2.78103e+06 | 0.174724 | 2.68551 | 14.2696 | 2.69655 | 0.0046152 | 0.0625372 | 0.000722113 | 2(Loss) | true |
| simdjson (ondemand) | 1761.61 | 0.198693 | 9004.4ms | 5373214 | 30 | 1.00215e+09 | 2.90886e+06 | 0.102205 | 2.81839 | 13.7967 | 2.30367 | 0.00640685 | 0.0644929 | 0.00153284 | 3(Loss) | true |
| Glaze | 1656.02 | 0.125256 | 9602.92ms | 5373214 | 160 | 2.40354e+09 | 3.09435e+06 | 0.14888 | 3.009 | 16.0019 | 2.99628 | 0.00489927 | 0.0406228 | 0.00343534 | 4(Loss) | true |
