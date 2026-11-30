
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3015.81 | 0.182541 | 849.009ms | 3770 | 30 | 142.075 | 1192.17 | 0.089393 | 1.76763 | 6.77825 | 1.09947 | 0.000291777 | 0.000114943 | 5.30504e-05 | 1(Win) | true |
| simdjson (ondemand) | 2731.62 | 0.0574019 | 855.944ms | 3770 | 320 | 182.66 | 1316.2 | 0.039666 | 1.94444 | 7.46844 | 1.08753 | 0.000530504 | 4.14456e-05 | 2.48674e-06 | 2(Loss) | true |
