
----
### Twitter Partial Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 5629.07 | 0.379473 | 52.5712ms | 2889 | 1280 | 4415.65 | 489.453 | 0.111607 | 0.520656 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 5606.7 | 0.324942 | 52.455ms | 2889 | 640 | 1631.82 | 491.406 | 0.479233 | 0.519198 | 1(Tie) | true |
| simdjson (ondemand) | 4410.47 | 0.386468 | 66.3684ms | 2889 | 320 | 1865.11 | 624.688 | 0.249501 | 0.666402 | 3(Loss) | true |
| Glaze | 3102.23 | 0.215774 | 93.7006ms | 2889 | 320 | 1175.16 | 888.125 | 0.140548 | 0.948421 | 4(Loss) | true |
