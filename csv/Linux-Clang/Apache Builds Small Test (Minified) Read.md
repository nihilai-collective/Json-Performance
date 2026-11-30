
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2971.06 | 0.292721 | 822.174ms | 2632 | 640 | 3914.16 | 844.841 | 0.030322 | 1.78508 | 6.70441 | 1.32713 | 0.00100565 | 6.53021e-05 | 2.31525e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2089.59 | 0.191046 | 857.915ms | 2632 | 1280 | 6741.16 | 1201.22 | 0.00162592 | 2.49805 | 10.2698 | 1.66869 | 0.000788077 | 9.73594e-05 | 2.34494e-05 | 2(Loss) | true |
| Glaze | 1962.91 | 0.132921 | 879.133ms | 2632 | 2560 | 7396.07 | 1278.75 | 0.0392685 | 2.65307 | 11.3583 | 2.13336 | 0.00175811 | 3.78455e-05 | 9.35007e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1382.35 | 0.23832 | 924.848ms | 2632 | 640 | 11985 | 1815.8 | 0.00808805 | 3.73693 | 12.9616 | 2.22341 | 0.00454324 | 7.77688e-05 | 2.84954e-05 | 4(Loss) | true |
