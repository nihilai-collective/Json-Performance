
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze STATISTICAL TIE | 1700.47 | 0.294755 | 233.529ms | 3370 | 30 | 931.034 | 1890 | 0 | 1.43141 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1690.28 | 0.278639 | 228.551ms | 3370 | 4890 | 137257 | 1901.39 | 0.123935 | 1.44148 | 1(Tie) | true |
| Jsonifier (two-stage) | 1590.54 | 0.181438 | 242.357ms | 3370 | 160 | 2150.55 | 2020.62 | 0.0309406 | 1.53235 | 3(Loss) | true |
| simdjson (ondemand) | 1298.53 | 0.245681 | 295.074ms | 3370 | 4890 | 180803 | 2475.01 | 0.0516433 | 1.88408 | 4(Loss) | true |
