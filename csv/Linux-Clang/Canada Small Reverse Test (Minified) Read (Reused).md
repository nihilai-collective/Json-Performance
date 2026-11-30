
----
### Canada Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 894.104 | 0.0555939 | 1307.18ms | 4630 | 2560 | 19296.5 | 4938.48 | 0.0693461 | 5.76885 | 29.3328 | 5.59806 | 0.00229085 | 6.51323e-05 | 1.95734e-05 | 1(Win) | true |
| simdjson (ondemand) | 798.483 | 0.105065 | 1370.28ms | 4630 | 80 | 2700.47 | 5529.88 | 0.0710285 | 6.50238 | 32.1367 | 5.58748 | 0.00294276 | 3.50972e-05 | 0 | 2(Loss) | true |
