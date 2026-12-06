
----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 827.898 | 0.0542933 | 1304.64ms | 4857 | 1280 | 11811 | 5594.89 | 0.00597679 | 6.26106 | 27.3659 | 5.27919 | 0.0069571 | 5.77453e-05 | 2.38058e-05 | 1(Win) | true |
| simdjson (ondemand) | 224.552 | 0.0696336 | 2789.62ms | 4857 | 160 | 33011 | 20627.7 | 0.0235671 | 22.5495 | 105.333 | 22.1454 | 0.0501493 | 3.73173e-05 | 1.2868e-06 | 2(Loss) | true |
