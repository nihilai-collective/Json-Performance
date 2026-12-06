
----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6014.32 | 0.0630212 | 8155.79ms | 466906 | 1280 | 2.78656e+06 | 74036 | 0.0746901 | 0.842184 | 4.4656 | 0.727618 | 0.00115495 | 1.86065e-06 | 7.52962e-07 | 1(Win) | true |
| simdjson (ondemand) | 4455.93 | 0.036384 | 5478.37ms | 466906 | 2560 | 3.3841e+06 | 99929 | 0.0813225 | 1.13439 | 5.73531 | 0.843176 | 0.00184287 | 2.63453e-06 | 1.27585e-06 | 2(Loss) | true |
