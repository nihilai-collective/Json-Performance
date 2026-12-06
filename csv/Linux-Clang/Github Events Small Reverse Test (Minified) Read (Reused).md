
----
### Github Events Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1045.12 | 0.0545553 | 876.926ms | 1691 | 2560 | 1814.14 | 1543.04 | 0.0368472 | 5.06032 | 18.8208 | 3.75872 | 0.00195982 | 7.46138e-05 | 6.46807e-06 | 1(Win) | true |
| simdjson (ondemand) | 734.728 | 0.0807253 | 945.456ms | 1691 | 640 | 2009.25 | 2194.91 | 0.222242 | 7.04029 | 28.5612 | 5.00118 | 0.00390394 | 5.08205e-05 | 9.24009e-07 | 2(Loss) | true |
