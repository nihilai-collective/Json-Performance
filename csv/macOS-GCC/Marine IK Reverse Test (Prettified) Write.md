
----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 6174.77 | 0.651073 | 10026.8ms | 10018896 | 80 | 8.11986e+09 | 1.54739e+06 | 0.462121 | 1(Win) | true |
| Glaze | 3038 | 0.166603 | 9655.01ms | 9930228 | 80 | 2.15773e+09 | 3.11725e+06 | 0.553273 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 281.541 | 0.758215 | 9727.71ms | 10018896 | 30 | 1.98639e+12 | 3.39374e+07 | 5.86843 | -(Loss) | false |
