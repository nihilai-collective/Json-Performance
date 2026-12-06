
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1427.06 | 0.18134 | 345.073ms | 4390 | 80 | 2264.24 | 2933.75 | 0.384944 | 1.71827 | 1(Win) | true |
| Jsonifier (two-stage) | 1190.48 | 0.212906 | 395.993ms | 4390 | 4890 | 274138 | 3516.75 | 0.0708728 | 2.06291 | 2(Loss) | true |
| Glaze | 912.12 | 0.19119 | 508.926ms | 4390 | 30 | 2310.34 | 4590 | 0.145033 | 2.68864 | 3(Loss) | true |
| simdjson (ondemand) | 622.316 | 0.231917 | 747.553ms | 4390 | 40 | 9737.18 | 6727.5 | 0.260805 | 3.96011 | 4(Loss) | true |
