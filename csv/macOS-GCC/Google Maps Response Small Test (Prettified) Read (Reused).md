
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2841.75 | 0.693682 | 370.409ms | 9378 | 320 | 152518 | 3147.2 | 0.459653 | 1(Win) | true |
| Jsonifier (two-stage) | 2624.28 | 1.65069 | 387.827ms | 9378 | 80 | 253174 | 3408 | 0.0938086 | 2(Loss) | true |
| simdjson (reflection) | 2239.41 | 0.116503 | 461.914ms | 9378 | 4890 | 105860 | 3993.7 | 0.377126 | 3(Loss) | true |
| Glaze | 1908.08 | 0.405721 | 518.722ms | 9378 | 640 | 231452 | 4687.2 | 0.0683177 | 4(Loss) | true |
| simdjson (ondemand) | 1664.44 | 0.195871 | 588.162ms | 9378 | 2560 | 283572 | 5373.3 | 0.117384 | 5(Loss) | true |
