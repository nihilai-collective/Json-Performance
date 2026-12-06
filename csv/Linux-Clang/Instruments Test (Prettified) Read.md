
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13924.9 | 0.087663 | 1998.71ms | 183677 | 320 | 38914.1 | 12579.5 | 0.0686908 | 0.369308 | 2.03941 | 0.128739 | 2.45165e-05 | 1.48018e-06 | 6.12488e-07 | 1(Win) | true |
| simdjson (stage-1) | 12865.9 | 0.0652142 | 2079.23ms | 183677 | 2560 | 201815 | 13614.9 | 0.085262 | 0.400361 | 1.9277 | 0.0823512 | 2.97269e-05 | 2.49887e-06 | 1.39511e-06 | 2(Loss) | true |
