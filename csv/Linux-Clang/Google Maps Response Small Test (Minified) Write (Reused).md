
----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11725.1 | 0.18405 | 771.405ms | 4390 | 2560 | 1105.62 | 357.064 | 0.0423195 | 0.475961 | 2.13804 | 0.284055 | 0.000228146 | 2.24231e-05 | 3.73719e-06 | 1(Win) | true |
| Glaze | 3757.2 | 0.302925 | 848.019ms | 4390 | 1280 | 14584.1 | 1114.29 | 0.00624032 | 1.36813 | 5.37927 | 0.771071 | 0.000553638 | 2.61603e-05 | 8.7201e-06 | 2(Loss) | true |
