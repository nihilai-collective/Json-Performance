
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2476.57 | 0.0593042 | 1000.66ms | 6701 | 2560 | 5995.02 | 2580.41 | 0.0366358 | 2.11109 | 8.82495 | 1.5141 | 0.00146667 | 2.09857e-05 | 1.8071e-06 | 1(Win) | true |
| simdjson (ondemand) | 2135.3 | 0.0899689 | 1044.61ms | 6701 | 640 | 4640.09 | 2992.82 | 0.271319 | 2.43064 | 9.94105 | 1.54455 | 0.00181526 | 1.65554e-05 | 1.86539e-06 | 2(Loss) | true |
