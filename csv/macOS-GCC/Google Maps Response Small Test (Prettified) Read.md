
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2469.78 | 0.427372 | 367.59ms | 9378 | 1280 | 306568 | 3621.2 | 0.0662325 | 1(Win) | true |
| Jsonifier (two-stage) | 2303.99 | 0.166966 | 401.687ms | 9378 | 4890 | 205412 | 3881.78 | 0.0999687 | 2(Loss) | true |
| simdjson (reflection) | 1799.51 | 0.611686 | 484.79ms | 9378 | 640 | 591493 | 4970 | 1.99558 | 3(Loss) | true |
| Glaze | 1675.83 | 0.513877 | 543.828ms | 9378 | 320 | 240675 | 5336.8 | 0.105042 | 4(Loss) | true |
| simdjson (ondemand) | 1490.86 | 0.392683 | 603.766ms | 9378 | 30 | 16647.7 | 5998.93 | 0 | 5(Loss) | true |
