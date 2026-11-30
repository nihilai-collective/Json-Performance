
----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 16410.7 | 0.121332 | 3535.49ms | 475954 | 4890 | 5.5073e+06 | 27659.2 | 0.108316 | 0.305987 | 1.0955 | 0.14261 | 0.000286175 | 0.000331358 | 1.04528e-05 | 1(Win) | true |
| Glaze | 7022 | 0.610639 | 7302.02ms | 475954 | 320 | 4.98572e+07 | 64640.4 | 0.111844 | 0.712801 | 2.35134 | 0.334375 | 0.000335537 | 0.0017415 | 2.03933e-05 | 2(Loss) | true |
