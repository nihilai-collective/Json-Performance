
----
### Canada Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 5868.98 | 0.421033 | 245.777ms | 14795 | 2560 | 262287 | 2404.1 | 1.0577 | 1(Win) | true |
| Glaze | 3714.82 | 0.277361 | 386.032ms | 14795 | 2560 | 284111 | 3798.2 | 0.0368732 | 2(Loss) | true |
| simdjson (reflection) | 337.131 | 0.198128 | 4214.1ms | 14795 | 320 | 2.20027e+06 | 41852 | 0.00573482 | 3(Loss) | true |
