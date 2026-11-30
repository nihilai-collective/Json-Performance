
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1434.48 | 0.221741 | 645.748ms | 8051 | 40 | 5634.62 | 5352.5 | 0.547902 | 1.71902 | 1(Win) | true |
| Jsonifier (two-stage) | 1281.54 | 0.0993406 | 727.561ms | 8051 | 80 | 2833.86 | 5991.25 | 0.436228 | 1.92198 | 2(Loss) | true |
| Glaze | 1077.59 | 0.438768 | 846.042ms | 8051 | 640 | 625516 | 7125.16 | 0.31899 | 2.28928 | 3(Loss) | true |
| simdjson (ondemand) | 839.703 | 0.559203 | 1062.39ms | 8051 | 320 | 836638 | 9143.75 | 0.598226 | 2.93856 | 4(Loss) | true |
