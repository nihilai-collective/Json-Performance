
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4716.41 | 0.0606932 | 7038.64ms | 1151920 | 640 | 1.27904e+07 | 232922 | 0.00727629 | 1.0659 | 5.41709 | 1.01078 | 0.00318375 | 0.0121431 | 1.4469e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 4368.64 | 0.0404997 | 7591.87ms | 1151920 | 1280 | 1.3276e+07 | 251464 | 0.221604 | 1.15366 | 5.52682 | 0.852368 | 0.00485102 | 0.0457024 | 2.38983e-05 | 2(Loss) | true |
| simdjson (reflection) | 3548.43 | 0.0714661 | 9081.98ms | 1151920 | 320 | 1.56647e+07 | 309589 | 0.187487 | 1.41566 | 6.25046 | 0.95119 | 0.00477242 | 0.0346039 | 2.01294e-05 | 3(Loss) | true |
| simdjson (ondemand) | 3516.62 | 0.0392078 | 9022.82ms | 1151920 | 1280 | 1.92021e+07 | 312389 | 0.202236 | 1.42661 | 6.4253 | 0.973455 | 0.0042739 | 0.0337103 | 3.02464e-05 | 4(Loss) | true |
| Glaze | 2881.46 | 0.0984708 | 5424.89ms | 1151920 | 40 | 5.6376e+06 | 381250 | 0.0593094 | 1.75202 | 7.99466 | 1.49565 | 0.00531172 | 0.00988267 | 1.95543e-05 | 5(Loss) | true |
