
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1069.46 | 0.19126 | 585.864ms | 5094 | 40 | 3019.23 | 4542.5 | 0.383772 | 2.30231 | 1(Win) | true |
| Jsonifier (two-stage) | 893.531 | 0.0959583 | 674.765ms | 5094 | 160 | 4354.95 | 5436.88 | 0.263701 | 2.75475 | 2(Loss) | true |
| Glaze | 733.597 | 0.595584 | 795.651ms | 5094 | 320 | 497782 | 6622.19 | 0.0897412 | 3.35916 | 3(Loss) | true |
| simdjson (ondemand) | 508.482 | 0.180268 | 1106.13ms | 5094 | 4890 | 1.45048e+06 | 9553.97 | 0.291662 | 4.8526 | 4(Loss) | true |
