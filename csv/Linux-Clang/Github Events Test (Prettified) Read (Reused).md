
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1877.54 | 0.0465474 | 4571.36ms | 65103 | 1280 | 303267 | 33068.3 | 0.0405718 | 2.71021 | 9.61017 | 1.7851 | 0.00910818 | 9.39617e-06 | 3.19206e-06 | 1(Win) | true |
| simdjson (ondemand) | 1450.84 | 0.0257499 | 5586.96ms | 65103 | 4890 | 593774 | 42793.8 | 0.0292439 | 3.51759 | 13.7981 | 2.44487 | 0.0129583 | 3.16817e-05 | 1.5043e-05 | 2(Loss) | true |
