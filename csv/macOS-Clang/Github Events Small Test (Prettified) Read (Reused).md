
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2350.37 | 0.11844 | 106.458ms | 2158 | 4890 | 5259.42 | 875.62 | 0.241026 | 1(Win) | true |
| Jsonifier (two-stage) | 2139.05 | 0.0553139 | 115.705ms | 2158 | 640 | 181.263 | 962.123 | 0.0667024 | 2(Loss) | true |
| Glaze | 1959.1 | 0.0511622 | 121.984ms | 2158 | 2560 | 739.484 | 1050.5 | 0.00751189 | 3(Loss) | true |
| simdjson (ondemand) | 1571.35 | 0.138419 | 147.015ms | 2158 | 4890 | 16071.5 | 1309.72 | 0.152715 | 4(Loss) | true |
