
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2251.6 | 0.0797887 | 846.978ms | 2889 | 320 | 305.032 | 1223.65 | 0.00945011 | 2.36519 | 8.89443 | 1.51679 | 0.000590602 | 5.84112e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2134.89 | 0.0932326 | 857.274ms | 2889 | 160 | 231.633 | 1290.54 | 0.00629619 | 2.4898 | 9.42575 | 1.43094 | 0.000614399 | 5.84112e-05 | 0 | 2(Loss) | true |
