
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2156.44 | 0.438712 | 604.798ms | 11579 | 640 | 323003 | 5120.75 | 0.0231541 | 1.14179 | 1(Win) | true |
| Jsonifier | 2066.73 | 0.0459204 | 625.783ms | 11579 | 40 | 240.794 | 5343.02 | 0.275766 | 1.19164 | 2(Loss) | true |
| simdjson (ondemand) | 1821.19 | 0.1846 | 702.103ms | 11579 | 2560 | 320727 | 6063.4 | 0.158216 | 1.35278 | 3(Loss) | true |
| Glaze | 1631.24 | 0.232938 | 764.051ms | 11579 | 2560 | 636538 | 6769.44 | 0.125364 | 1.51139 | 4(Loss) | true |
