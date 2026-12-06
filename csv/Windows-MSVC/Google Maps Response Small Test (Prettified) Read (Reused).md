
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2200.14 | 0.152226 | 469.992ms | 9378 | 80 | 3063.29 | 4065 | 0.184843 | 1.11882 | 1(Win) | true |
| Jsonifier (two-stage) | 2092.39 | 0.273072 | 478.751ms | 9378 | 2560 | 348763 | 4274.34 | 0.147352 | 1.17404 | 2(Loss) | true |
| Glaze | 1525.72 | 0.0674279 | 642.108ms | 9378 | 160 | 2499.61 | 5861.88 | 0.010661 | 1.61455 | 3(Loss) | true |
| simdjson (ondemand) | 1212.96 | 0.275373 | 815.663ms | 9378 | 30 | 12367.8 | 7373.33 | 0.226552 | 2.02878 | 4(Loss) | true |
