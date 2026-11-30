
----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 776.383 | 0.0624001 | 8028.57ms | 56369 | 2560 | 4.77903e+06 | 69241.1 | 0.0902431 | 6.50751 | 31.4283 | 6.68229 | 0.0119851 | 4.37685e-05 | 2.6742e-05 | 1(Win) | true |
| simdjson (ondemand) | 217.152 | 0.0716692 | 6610.35ms | 56369 | 160 | 5.0366e+06 | 247558 | 0.156685 | 23.2836 | 137.594 | 27.6042 | 0.0328399 | 4.27983e-05 | 1.75185e-05 | 2(Loss) | true |
