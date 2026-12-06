
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 493.721 | 0.166828 | 912.331ms | 4630 | 30 | 6678.16 | 8943.33 | 0.11194 | 4.99859 | 1(Win) | true |
| Jsonifier (two-stage) | 438.809 | 0.149651 | 1044.49ms | 4630 | 40 | 9070.51 | 10062.5 | 0.324028 | 5.61653 | 2(Loss) | true |
| simdjson (ondemand) | 161.366 | 0.119463 | 2842.57ms | 4630 | 30 | 32057.5 | 27363.3 | 0.182393 | 15.3175 | 3(Loss) | true |
| Glaze | 149.063 | 0.183782 | 2943.68ms | 4630 | 1280 | 3.79348e+06 | 29621.8 | 0.257013 | 16.5902 | 4(Loss) | true |
