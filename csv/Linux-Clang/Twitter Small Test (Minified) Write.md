
----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 8698.59 | 0.491331 | 765.16ms | 2963 | 80 | 203.8 | 324.85 | 0.681853 | 0.663306 | 1.61492 | 0.233547 | 0.000337496 | 5.06244e-05 | 2.53122e-05 | 1(Win) | true |
| Glaze | 4604.08 | 0.34218 | 796.116ms | 2963 | 2560 | 11290.9 | 613.746 | 0.710077 | 1.16867 | 3.08707 | 0.452245 | 0.00034356 | 7.56729e-05 | 1.25243e-05 | 2(Loss) | true |
