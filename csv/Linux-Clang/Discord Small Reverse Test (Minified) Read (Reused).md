
----
### Discord Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 844.952 | 0.0968969 | 1303.53ms | 4857 | 4890 | 137975 | 5481.97 | 0.00857512 | 6.07245 | 26.7085 | 5.33354 | 0.00726129 | 6.17665e-05 | 2.01678e-05 | 1(Win) | true |
| simdjson (ondemand) | 236.025 | 0.0463924 | 2707.33ms | 4857 | 1280 | 106102 | 19625 | 0.205445 | 21.568 | 113.527 | 21.8248 | 0.045022 | 7.04524e-05 | 2.63795e-05 | 2(Loss) | true |
