
----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7671.27 | 0.111029 | 7887.92ms | 10018896 | 80 | 1.5299e+08 | 1.24552e+06 | 0.1837 | 0.322727 | 1(Win) | true |
| Glaze | 3541.58 | 0.101968 | 8364.51ms | 9930228 | 160 | 1.18953e+09 | 2.67401e+06 | 0.303656 | 0.699038 | 2(Loss) | true |
| simdjson (reflection) | 236.9 | 0.201926 | 12102.7ms | 10018896 | 30 | 1.98984e+11 | 4.03325e+07 | 0.302802 | 10.4508 | 3(Loss) | true |
