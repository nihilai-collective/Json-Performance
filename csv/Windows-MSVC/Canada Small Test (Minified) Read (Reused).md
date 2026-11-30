
----
### Canada Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 781.869 | 0.0897944 | 702.736ms | 4630 | 2560 | 65831.4 | 5647.38 | 0.0573775 | 3.87531 | 1(Win) | true |
| Jsonifier (two-stage) | 706.623 | 0.112033 | 764.692ms | 4630 | 4890 | 239656 | 6248.75 | 0.0143349 | 4.28732 | 2(Loss) | true |
| simdjson (ondemand) | 392.4 | 0.108448 | 1265.16ms | 4630 | 4890 | 728205 | 11252.6 | 0.00658337 | 7.72925 | 3(Loss) | true |
| Glaze | 374.559 | 0.0402845 | 1314.38ms | 4630 | 4890 | 110282 | 11788.6 | 0.0306116 | 8.10136 | 4(Loss) | true |
