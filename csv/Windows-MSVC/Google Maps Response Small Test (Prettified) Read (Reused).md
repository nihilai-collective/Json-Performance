
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2394.83 | 0.17012 | 427.121ms | 9378 | 640 | 25832.3 | 3734.53 | 0.020924 | 1.26302 | 1(Win) | true |
| Jsonifier (two-stage) | 2198.97 | 0.164657 | 457.784ms | 9378 | 4890 | 219306 | 4067.16 | 0.165691 | 1.37563 | 2(Loss) | true |
| Glaze | 1784.55 | 0.0657688 | 548.466ms | 9378 | 4890 | 53126.5 | 5011.66 | 0.0985751 | 1.69615 | 3(Loss) | true |
| simdjson (ondemand) | 1456.31 | 0.137992 | 665.899ms | 9378 | 80 | 5745.25 | 6141.25 | 0.0610998 | 2.07942 | 4(Loss) | true |
