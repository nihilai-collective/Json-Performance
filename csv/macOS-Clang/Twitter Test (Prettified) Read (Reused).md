
----
### Twitter Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3124.38 | 0.121645 | 5702.61ms | 631514 | 320 | 1.75945e+07 | 192761 | 0.127096 | 1(Win) | true |
| Jsonifier (two-stage) | 2763.11 | 0.273134 | 6353.89ms | 631514 | 30 | 1.06326e+07 | 217964 | 0.0522749 | 2(Loss) | true |
| Glaze | 2315.47 | 0.0933306 | 7444.64ms | 631514 | 320 | 1.88576e+07 | 260102 | 0.113352 | 3(Loss) | true |
| simdjson (ondemand) | 1207.41 | 0.0518465 | 6854.31ms | 631514 | 640 | 4.28034e+07 | 498804 | 0.12566 | 4(Loss) | true |
