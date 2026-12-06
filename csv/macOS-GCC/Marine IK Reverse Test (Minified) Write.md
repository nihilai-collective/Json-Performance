
----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1375.14 | 0.255501 | 8726.48ms | 1922245 | 320 | 3.71243e+09 | 1.3331e+06 | 0.887236 | 1(Win) | true |
| simdjson (reflection) | 1074.37 | 0.513042 | 5183.94ms | 1922245 | 80 | 6.13062e+09 | 1.70629e+06 | 0.184387 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 741.441 | 0.643747 | 7393.27ms | 1833577 | 160 | 3.68804e+10 | 2.35843e+06 | 5.26049 | -(Loss) | false |
