
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1903.64 | 0.0816281 | 1050.6ms | 5094 | 4890 | 21219.6 | 2551.96 | 0.169681 | 2.68148 | 8.48724 | 1.56027 | 0.014796 | 4.58055e-05 | 1.06384e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1743.5 | 0.0949486 | 1080.26ms | 5094 | 4890 | 34226.2 | 2786.35 | 0.245301 | 2.92859 | 13.4554 | 2.08167 | 0.00172837 | 5.12251e-05 | 1.28063e-05 | 2(Loss) | true |
| Glaze | 1634.43 | 0.177494 | 1092.59ms | 5094 | 1280 | 35625.7 | 2972.3 | 0.15075 | 3.1317 | 13.3186 | 2.47389 | 0.00384214 | 4.09489e-05 | 7.51497e-06 | 3(Loss) | true |
| simdjson (ondemand) | 979.996 | 0.171091 | 1290.01ms | 5094 | 1280 | 92073.4 | 4957.18 | 0.0463758 | 5.19527 | 19.8644 | 3.15744 | 0.00460852 | 5.79726e-05 | 1.68703e-05 | 4(Loss) | true |
