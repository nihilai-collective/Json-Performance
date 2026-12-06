
----
### Discord Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 760.42 | 0.0200792 | 8193.39ms | 56369 | 4890 | 985316 | 70694.7 | 0.314389 | 6.69236 | 32.0987 | 6.6103 | 0.0093072 | 3.17402e-05 | 2.28483e-05 | 1(Win) | true |
| simdjson (ondemand) | 204.6 | 0.0582555 | 6991.73ms | 56369 | 640 | 1.49943e+07 | 262746 | 0.0532147 | 24.8581 | 130.706 | 27.7835 | 0.031162 | 4.87302e-05 | 2.89665e-05 | 2(Loss) | true |
