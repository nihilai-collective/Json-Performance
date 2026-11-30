
----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10586.6 | 0.34305 | 760.188ms | 2866 | 4890 | 3835.89 | 258.179 | 0.294607 | 0.552933 | 1.54501 | 0.254362 | 0.000350916 | 4.87344e-05 | 6.35046e-06 | 1(Win) | true |
| Glaze | 3513.92 | 0.218438 | 810.816ms | 2866 | 4890 | 14116.7 | 777.83 | 0.188099 | 1.50787 | 4.17969 | 0.720167 | 0.000360335 | 8.29127e-05 | 1.69108e-05 | 2(Loss) | true |
