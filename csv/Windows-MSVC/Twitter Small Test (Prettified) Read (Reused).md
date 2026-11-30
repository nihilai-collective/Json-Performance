
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE | 1806.76 | 0.238997 | 221.106ms | 3808 | 40 | 923.077 | 2010 | 0.330579 | 1.35597 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1795.6 | 0.330614 | 225.781ms | 3808 | 40 | 1788.46 | 2022.5 | 0.0411862 | 1.36094 | 1(Tie) | true |
| Jsonifier (two-stage) | 1737.08 | 0.132747 | 225.688ms | 3808 | 160 | 1232.31 | 2090.62 | 0.149254 | 1.40518 | 3(Loss) | true |
| Glaze | 1549.27 | 0.149428 | 261.695ms | 3808 | 640 | 7852.01 | 2344.06 | 0.385126 | 1.5776 | 4(Loss) | true |
