
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2613.31 | 0.0490393 | 827.709ms | 2821 | 4890 | 1246.29 | 1029.47 | 0.0278633 | 2.04576 | 7.61255 | 1.31336 | 0.000538541 | 5.46587e-05 | 7.17667e-06 | 1(Win) | true |
| simdjson (ondemand) | 2220.3 | 0.0868397 | 843.166ms | 2821 | 320 | 354.297 | 1211.69 | 0.0108308 | 2.38936 | 9.02588 | 1.44169 | 0.000553882 | 5.42804e-05 | 1.32932e-05 | 2(Loss) | true |
