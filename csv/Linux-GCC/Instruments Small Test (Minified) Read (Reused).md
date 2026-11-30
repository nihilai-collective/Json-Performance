
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2567.54 | 0.0893166 | 174.335ms | 4669 | 30 | 71.9782 | 1734.23 | 0.09793 | 0.947783 | 1(Win) | true |
| Jsonifier (two-stage) | 2096.88 | 0.206338 | 218.605ms | 4669 | 4890 | 93878.3 | 2123.49 | 0.403222 | 1.16524 | 2(Loss) | true |
| Glaze | 1729.44 | 0.071428 | 263.676ms | 4669 | 80 | 270.559 | 2574.65 | 0.138073 | 1.41616 | 3(Loss) | true |
| simdjson (reflection) | 1589.74 | 0.150886 | 293.008ms | 4669 | 30 | 535.817 | 2800.9 | 0.0237962 | 1.54176 | 4(Loss) | true |
| simdjson (ondemand) | 1123.37 | 0.308601 | 410.414ms | 4669 | 640 | 95758.9 | 3963.72 | 0.167342 | 2.18863 | 5(Loss) | true |
