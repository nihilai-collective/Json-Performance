
----
### Discord Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1048.43 | 0.105078 | 8738.64ms | 83958 | 160 | 1.03037e+06 | 76370.1 | 0.216476 | 4.89171 | 22.7285 | 4.85093 | 0.0062998 | 4.76429e-06 | 1.71217e-06 | 1(Win) | true |
| simdjson (ondemand) | 303.536 | 0.044529 | 7028.02ms | 83958 | 1280 | 1.76603e+07 | 263786 | 0.325757 | 16.8593 | 92.4397 | 18.4975 | 0.02344 | 3.46714e-05 | 8.83999e-06 | 2(Loss) | true |
