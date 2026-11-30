
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2361.03 | 0.309857 | 73.1947ms | 1691 | 30 | 134.378 | 683.033 | 0.342784 | 1.00654 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1802.39 | 0.259667 | 93.4407ms | 1691 | 4890 | 26395.6 | 894.736 | 0.317598 | 1.3308 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1797.15 | 0.440215 | 91.6768ms | 1691 | 4890 | 76306 | 897.346 | 0.3513 | 1.33492 | 2(Tie) | true |
| simdjson (ondemand) | 1385.73 | 0.239693 | 119.454ms | 1691 | 4890 | 38049.7 | 1163.77 | 0.197287 | 1.74385 | 4(Loss) | true |
