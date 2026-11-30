
----
### Random Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1004.52 | 0.113932 | 5623.52ms | 409725 | 80 | 1.57126e+07 | 388987 | 0.088546 | 5.03669 | 25.1417 | 4.95328 | 0.0117565 | 0.00634114 | 9.39655e-06 | 1(Win) | true |
| simdjson (ondemand) | 491.231 | 0.0610825 | 5334.87ms | 409725 | 40 | 9.44294e+06 | 795439 | 0.0500341 | 10.2837 | 43.8352 | 8.73407 | 0.0337346 | 0.0135867 | 1.0922e-05 | 2(Loss) | true |
