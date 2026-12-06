
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2020.5 | 0.595247 | 441.304ms | 8051 | 640 | 327458 | 3800.06 | 2.65714 | 1(Win) | true |
| Jsonifier (two-stage) | 1967.14 | 0.0334311 | 480.962ms | 8051 | 320 | 544.855 | 3903.14 | 0.0402883 | 2(Loss) | true |
| Glaze | 1522.92 | 0.0994433 | 582.298ms | 8051 | 160 | 4021.78 | 5041.66 | 0.0205828 | 3(Loss) | true |
| simdjson (ondemand) | 1177.91 | 0.0730378 | 722.498ms | 8051 | 4890 | 110835 | 6518.33 | 0.0369049 | 4(Loss) | true |
