
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1628.17 | 0.132138 | 464.356ms | 6701 | 80 | 2151.9 | 3925 | 0.0636537 | 1.50748 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1454.99 | 0.700707 | 499.485ms | 6701 | 640 | 606199 | 4392.19 | 0.085306 | 1.68918 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1442.13 | 0.45803 | 496.576ms | 6701 | 2560 | 1.05462e+06 | 4431.33 | 0.198825 | 1.70108 | 2(Tie) | true |
| simdjson (ondemand) | 1158.25 | 0.256326 | 620.01ms | 6701 | 2560 | 512040 | 5517.46 | 0.00212398 | 2.12547 | 4(Loss) | true |
