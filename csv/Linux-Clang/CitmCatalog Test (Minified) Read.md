
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10738.9 | 0.0178837 | 5181.76ms | 500299 | 4890 | 308721 | 44429.5 | 0.146165 | 0.473639 | 2.5935 | 0.189557 | 2.42783e-05 | 4.39451e-06 | 3.6048e-06 | 1(Win) | true |
| simdjson (stage-1) | 9386.08 | 0.035462 | 5808.49ms | 500299 | 1280 | 415938 | 50833 | 0.0533864 | 0.540702 | 2.57783 | 0.112559 | 1.88856e-05 | 1.15087e-05 | 3.65406e-07 | 2(Loss) | true |
