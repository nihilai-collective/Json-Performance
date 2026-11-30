
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1358.17 | 0.106279 | 497.208ms | 5839 | 80 | 1518.99 | 4100 | 0 | 1.80796 | 1(Win) | true |
| Jsonifier | 1305.12 | 0.233926 | 516.869ms | 5839 | 30 | 2988.51 | 4266.67 | 0.156495 | 1.88384 | 2(Loss) | true |
| Glaze | 834.858 | 0.0889753 | 769.215ms | 5839 | 160 | 5635.22 | 6670 | 0.0374953 | 2.95099 | 3(Loss) | true |
| simdjson (ondemand) | 812.624 | 0.188307 | 792.082ms | 5839 | 40 | 6660.26 | 6852.5 | 0.0607681 | 3.03359 | 4(Loss) | true |
