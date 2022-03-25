import subprocess

# Each of these is a turn the player could try to submit. A return of -1
# means the state doesn't correspond with the one we have in the monitor.
def test_monitor():
    coms = 'a 0 100 60 2\na 0 100 60 2\na 1 999 50 2\na 1 92 50 2\nx\nq\n'
    p = subprocess.run(['./monitor'], input=coms, text=True, stdout=subprocess.PIPE, check=True)
    assert p.stdout.splitlines() == [
        '1 100 60 2 0', '1 92 50 2 1', '-1 92 50 2 1',
        '-1 92 50 2 1', '1 84 40 2 2', '-2 84 40 2 2']

if __name__ == '__main__':
    test_monitor()
