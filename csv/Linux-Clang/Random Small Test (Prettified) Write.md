
----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14788.1 | 0.216495 | 792.166ms | 9255 | 80 | 133.572 | 596.85 | 0.00837802 | 0.365455 | 1.49822 | 0.260292 | 0.00028363 | 1.75581e-05 | 0 | 1(Win) | true |
| Glaze | 3774.61 | 0.475288 | 971.959ms | 9255 | 320 | 39525 | 2338.32 | 0.154328 | 1.36392 | 4.93852 | 0.852296 | 0.000368044 | 2.46488e-05 | 4.72717e-06 | 2(Loss) | true |
