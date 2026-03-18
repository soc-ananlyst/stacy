describe 'database' do
  def run_script(commands)
    raw_output = nil
    IO.popen("../stacy", "r+") do |pipe|
      commands.each do |command|
        pipe.puts command
      end

      pipe.close_write

      # Read entire output
      raw_output = pipe.gets(nil)
    end
    raw_output.gsub!(/\e\[([;\d]+)?m/, "")
    raw_output.split("\n").map(&:strip).reject(&:empty?)
  end

  it 'inserts and retrieves a row' do
    result = run_script([
      "insert 1 user1 person1@example.com",
      "select",
      ".exit",
    ])
    # Check if the success message appeared at least once
    expect(result.any? { |line| line.include?("[+]Query Ok!....") }).to be true
  
  # Check if the data was actually printed in the SELECT output
    expect(result.any? { |line| line.include?("1") && line.include?("user1") }).to be true
  end

  
end