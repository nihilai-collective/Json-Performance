
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1071.21 | 0.128497 | 457.777ms | 5094 | 1280 | 43467.5 | 4535.08 | 0.143187 | 2.82609 | 1(Win) | true |
| Jsonifier (two-stage) | 842.395 | 0.133417 | 579.419ms | 5094 | 4890 | 289480 | 5766.91 | 0.018997 | 3.59604 | 2(Loss) | true |
| Glaze | 700.799 | 0.079207 | 693.238ms | 5094 | 2560 | 77178.8 | 6932.11 | 0.282547 | 4.32194 | 3(Loss) | true |
| simdjson (ondemand) | 562.79 | 0.1224 | 869.783ms | 5094 | 640 | 71445 | 8632.03 | 0.193308 | 5.3852 | 4(Loss) | true |
