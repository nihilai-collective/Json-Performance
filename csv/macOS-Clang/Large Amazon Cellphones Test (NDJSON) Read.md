
----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (generic) | 3306.82 | 0.0454921 | 9808.35ms | 10548466 | 160 | 3.06443e+08 | 3.04214e+06 | 0.223983 | 1(Win) | true |
| simdjson (ondemand) | 2762.3 | 0.332693 | 5978.52ms | 10548466 | 30 | 4.40399e+09 | 3.64182e+06 | 3.98609 | 2(Loss) | true |
