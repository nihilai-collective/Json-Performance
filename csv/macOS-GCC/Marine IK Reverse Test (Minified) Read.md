
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 661.346 | 0.165078 | 8308.83ms | 1834197 | 80 | 1.52512e+09 | 2.64495e+06 | 0.272838 | 1(Win) | true |
| Jsonifier (two-stage) | 569.183 | 0.308893 | 10288.4ms | 1834197 | 40 | 3.60467e+09 | 3.07322e+06 | 0.943618 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 520.753 | 1.18931 | 5049.15ms | 1834197 | 30 | 4.78784e+10 | 3.35904e+06 | 2.35637 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 514.14 | 1.29508 | 5361.7ms | 1834197 | 30 | 5.82432e+10 | 3.40224e+06 | 2.81683 | 3(Tie) | true |
| simdjson (ondemand) | 450.179 | 1.07417 | 6116.08ms | 1834197 | 30 | 5.22622e+10 | 3.88563e+06 | 0.595158 | 5(Loss) | true |
