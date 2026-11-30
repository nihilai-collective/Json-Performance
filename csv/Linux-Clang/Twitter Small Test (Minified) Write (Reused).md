
----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10166.4 | 0.352235 | 761.785ms | 2963 | 80 | 76.681 | 277.95 | 0.581239 | 0.57986 | 1.43469 | 0.192373 | 0.000337496 | 7.59366e-05 | 5.90618e-05 | 1(Win) | true |
| Glaze | 4931.28 | 0.295158 | 789.865ms | 2963 | 2560 | 7323.08 | 573.023 | 0.87858 | 1.09789 | 2.73068 | 0.379345 | 0.000340792 | 4.456e-05 | 4.08686e-06 | 2(Loss) | true |
