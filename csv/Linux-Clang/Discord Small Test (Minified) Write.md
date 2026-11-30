
----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9937.92 | 0.290838 | 785.105ms | 4857 | 4890 | 8985.8 | 466.093 | 0.334481 | 0.549581 | 1.75705 | 0.269714 | 0.000208373 | 3.11569e-05 | 9.97864e-06 | 1(Win) | true |
| Glaze | 3073.26 | 0.190589 | 889.004ms | 4857 | 4890 | 40349.9 | 1507.2 | 0.762319 | 1.66868 | 4.13959 | 0.628578 | 0.000410514 | 5.47352e-05 | 1.30522e-05 | 2(Loss) | true |
