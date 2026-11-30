
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1403.88 | 0.255749 | 347.843ms | 4390 | 4890 | 284451 | 2982.19 | 0.0642458 | 2.15098 | 1(Win) | true |
| Glaze | 1155.98 | 0.175426 | 411.802ms | 4390 | 640 | 25834.3 | 3621.72 | 0.0388433 | 2.61101 | 2(Loss) | true |
| Jsonifier (two-stage) | 1125.83 | 0.0841254 | 423.471ms | 4390 | 4890 | 47856.7 | 3718.69 | 0.0834454 | 2.68572 | 3(Loss) | true |
| simdjson (ondemand) | 723.882 | 0.0631778 | 625.873ms | 4390 | 4890 | 65287.7 | 5783.58 | 0.00244201 | 4.18308 | 4(Loss) | true |
