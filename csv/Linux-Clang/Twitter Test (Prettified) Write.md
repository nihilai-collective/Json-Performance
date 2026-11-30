
----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16334.8 | 0.184389 | 4972.69ms | 716365 | 2560 | 1.52246e+07 | 41823.4 | 0.338771 | 0.308134 | 1.07356 | 0.170528 | 0.000213911 | 0.0035809 | 1.71722e-05 | 1(Win) | true |
| Glaze | 4334.19 | 0.109838 | 8503.63ms | 716365 | 2560 | 7.67354e+07 | 157626 | 0.0298735 | 1.16007 | 2.81739 | 0.463499 | 0.000548059 | 0.047651 | 6.81511e-05 | 2(Loss) | true |
